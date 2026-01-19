#pragma once

#include <algorithm>
#include <atomic>
#include <bit>
#include "mpsc_stack.h"
#include <cstddef>
#include <mutex>
#include <memory>
#include <optional>
#include <unordered_set>

#include <iostream>

thread_local std::atomic<void*> hazard_ptr{nullptr};

struct ThreadState {
    std::atomic<void*>* ptr;
};

std::mutex threads_lock;
std::unordered_set<ThreadState*> threads;

template <class T>
T* Acquire(std::atomic<T*>* ptr) {
    T* value = ptr->load();
    do {
        hazard_ptr.store(value);

        T* new_value = ptr->load();
        if (new_value == value) {
            return value;
        }

        value = new_value;
    } while (true);
}

inline void Release() {
    hazard_ptr.store(nullptr);
}

MPSCStack<void*> free_list;
std::atomic<int> approximate_free_list_size = 0;

std::mutex scan_lock;
void ScanFreeList() {
    approximate_free_list_size.store(0);
    std::lock_guard<std::mutex> lock(scan_lock);

    std::vector<std::pair<void*, std::function<void(void*)>>> retired;
    auto ptr = free_list.Pop();
    while (ptr != std::nullopt) {
        retired.emplace_back(ptr->first, ptr->second);
        ptr = free_list.Pop();
    }

    std::vector<void*> hazard;
    {
        std::unique_lock guard(threads_lock);
        for (const auto& thread : threads) {
            if (auto ptr = thread->ptr->load(); ptr) {
                hazard.push_back(ptr);
            }
        }
    }

    std::sort(hazard.begin(), hazard.end());
    int new_size = 0;
    for (auto ptr : retired) {
        auto it = std::lower_bound(hazard.begin(), hazard.end(), ptr.first);
        if (it != hazard.end() && *it == ptr.first) {
            free_list.Push(ptr.first, ptr.second);
            ++new_size;
        } else {
            ptr.second(ptr.first);
        }
    }
    approximate_free_list_size.store(new_size);
}

template <class T, class Deleter = std::default_delete<T>>
void Retire(T* value, Deleter deleter = {}) {
    free_list.Push(value, [deleter](void* obj) { deleter(static_cast<T*>(obj)); });
    approximate_free_list_size.fetch_add(1);
    if (approximate_free_list_size.load() > 10) {
        ScanFreeList();
    }
}

inline void RegisterThread() {
    std::lock_guard<std::mutex> lock(threads_lock);
    ThreadState* state = new ThreadState(&hazard_ptr);
    threads.insert(state);
}

inline void UnregisterThread() {
    std::lock_guard<std::mutex> lock(threads_lock);
    for (auto thread : threads) {
        if (thread->ptr == &hazard_ptr) {
            delete thread;
            threads.erase(thread);
            return;
        }
    }
}
