#pragma once

#include <atomic>
#include <optional>
#include <stdexcept>
#include <utility>

template <class T>
class MPSCStack {
public:
    // Push adds one element to stack top.
    //
    // Safe to call from multiple threads.
    void Push(const T& value) {
        Node* new_head = new Node{value, nullptr};
        while (!head_.compare_exchange_weak(new_head->next, new_head)) {
        }
    }

    // Pop removes top element from the stack.
    //
    // Not safe to call concurrently.
    std::optional<T> Pop() {
        Node* cur_head = head_.load();
        while (cur_head && !head_.compare_exchange_weak(cur_head, cur_head->next)) {
        }

        if (!cur_head) {
            return std::nullopt;
        }

        T val = cur_head->value;
        delete cur_head;

        return val;
    }

    // DequeuedAll Pop's all elements from the stack and calls cb() for each.
    //
    // Not safe to call concurrently with Pop()
    template <class TFn>
    void DequeueAll(const TFn& cb) {
        while (head_) {
            Node* cur_head = head_.load();
            while (cur_head && !head_.compare_exchange_weak(cur_head, cur_head->next)) {
            }
            cb(cur_head->value);
            delete cur_head;
        }
    }

    ~MPSCStack() {
        DequeueAll([](int) {});
    }

private:
    struct Node {
        T value;
        Node* next;
    };

    std::atomic<Node*> head_;
};
