#pragma once

#include <atomic>
#include <optional>
#include <stdexcept>
#include <utility>
#include <functional>

template <typename T>
class MPSCStack {
public:
    // Push adds one element to stack top.
    //
    // Safe to call from multiple threads.
    void Push(const T& value, std::function<void(T)> deleter) {
        Node* new_head = new Node{value, deleter, nullptr};
        while (!head_.compare_exchange_weak(new_head->next, new_head)) {
        }
    }

    std::optional<std::pair<T, std::function<void(T)>>> Pop() {
        Node* cur_head = head_.load();
        while (cur_head && !head_.compare_exchange_weak(cur_head, cur_head->next)) {
        }

        if (!cur_head) {
            return std::nullopt;
        }

        T val = cur_head->value;
        auto deleter = cur_head->deleter;
        delete cur_head;

        return std::make_pair(val, deleter);
    }

    // DequeuedAll Pop's all elements from the stack and calls cb() for each.
    //
    // Not safe to call concurrently with Pop()
    void DequeueAll() {
        while (head_) {
            Node* cur_head = head_.load();
            while (cur_head && !head_.compare_exchange_weak(cur_head, cur_head->next)) {
            }
            cur_head->deleter(cur_head->value);
            delete cur_head;
        }
    }

    ~MPSCStack() {
        DequeueAll();
    }

private:
    struct Node {
        T value;
        std::function<void(T)> deleter;
        Node* next;
    };

    std::atomic<Node*> head_ = nullptr;
};
