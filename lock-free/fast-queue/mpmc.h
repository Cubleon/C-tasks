#pragma once

#include <atomic>
#include <queue>
#include <vector>

template <class T>
class MPMCBoundedQueue {
public:
    explicit MPMCBoundedQueue(int size) : size_(size), vals_(size), epochs_(size) {
        for (int i = 0; i < size; ++i) {
            epochs_[i] = i;
        }
    }

    bool Enqueue(const T& value) {
        int val = back_.load();
        while (true) {
            int d = epochs_[val % size_].load() - val;
            if (d == 0) {
                if (back_.compare_exchange_weak(val, val + 1)) {
                    vals_[val % size_] = value;
                    epochs_[val % size_].store(val + 1);
                    return true;
                }
            } else if (d < 0) {
                return false;
            } else {
                val = back_.load();
            }
        }

        return false;
    }

    bool Dequeue(T& data) {
        int val = front_.load();
        while (true) {
            int d = epochs_[val % size_].load() - val - 1;
            if (d == 0) {
                if (front_.compare_exchange_weak(val, val + 1)) {
                    data = vals_[val % size_];
                    epochs_[val % size_].store(val + size_);
                    return true;
                }
            } else if (d < 0) {
                return false;
            } else {
                val = front_.load();
            }
        }
    }

private:
    int size_ = 0;
    std::atomic<int> front_ = 0;
    std::atomic<int> back_ = 0;
    std::vector<T> vals_;
    std::vector<std::atomic<int>> epochs_;
};
