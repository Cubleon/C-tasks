#pragma once

#include <condition_variable>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include <optional>
#include <queue>
#include <mutex>

template <class T>
class BufferedChannel {
public:
    explicit BufferedChannel(int size) : limit_(size) {
    }

    void Send(const T& value) {
        std::unique_lock<std::mutex> lock(mtx_);
        if (closed_) {
            throw std::runtime_error("");
        }

        while (fifo_.size() == limit_ && !closed_) {
            cond_send_.wait(lock);
        }

        if (closed_) {
            throw std::runtime_error("");
        }

        fifo_.push(value);

        cond_receive_.notify_one();
    }

    std::optional<T> Recv() {
        std::unique_lock<std::mutex> lock(mtx_);

        while (fifo_.empty() && !closed_) {
            cond_receive_.wait(lock);
        }

        if (fifo_.empty()) {
            return std::nullopt;
        }

        T val = fifo_.front();
        fifo_.pop();

        cond_send_.notify_one();

        return val;
    }

    void Close() {
        std::unique_lock<std::mutex> lock(mtx_);
        closed_ = true;
        cond_receive_.notify_all();
        cond_send_.notify_all();
    }

private:
    mutable std::mutex mtx_;
    std::condition_variable cond_receive_;
    std::condition_variable cond_send_;
    std::queue<T> fifo_;
    bool closed_ = false;
    size_t limit_;
};
