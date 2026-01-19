#pragma once

#include <condition_variable>
#include <cstddef>
#include <memory>
#include <queue>
#include <stdexcept>
#include <utility>
#include <optional>
#include <mutex>

template <typename T>
struct State {
    State() = default;
    State(const T& value) : value(value) {
    }
    std::optional<T> value;
    bool flag = false;
    bool closed = false;
    std::condition_variable cond;
};

template <class T>
class UnbufferedChannel {
public:
    void Send(const T& value) {
        std::unique_lock<std::mutex> lock(mtx_);

        if (closed_) {
            throw std::runtime_error("");
        }

        if (!receivers_.empty()) {
            std::shared_ptr<State<T>> receiver = receivers_.front();
            receivers_.pop();

            receiver->value = value;
            receiver->flag = true;
            receiver->cond.notify_one();

            return;
        }

        std::shared_ptr<State<T>> state = std::make_shared<State<T>>(value);
        senders_.push(state);
        while (!state->flag && !state->closed) {
            state->cond.wait(lock);
        }

        if (state->closed) {
            throw std::runtime_error("");
        }
    }

    std::optional<T> Recv() {
        std::unique_lock<std::mutex> lock(mtx_);

        if (!senders_.empty()) {
            std::shared_ptr<State<T>> sender = senders_.front();
            senders_.pop();

            std::optional<T> rec = sender->value;
            sender->flag = true;
            sender->cond.notify_one();
            return rec;
        }

        if (closed_) {
            return std::nullopt;
        }

        std::shared_ptr<State<T>> state = std::make_shared<State<T>>();
        receivers_.push(state);
        while (!state->flag && !state->closed) {
            state->cond.wait(lock);
        }

        if (state->flag) {
            return state->value;
        }

        return std::nullopt;
    }

    void Close() {
        std::unique_lock<std::mutex> lock(mtx_);
        closed_ = true;
        while (!senders_.empty()) {
            std::shared_ptr<State<T>> state = senders_.front();
            senders_.pop();
            state->flag = true;
            state->closed = true;
            state->cond.notify_one();
        }
        while (!receivers_.empty()) {
            std::shared_ptr<State<T>> state = receivers_.front();
            receivers_.pop();
            state->flag = true;
            state->closed = true;
            state->cond.notify_one();
        }
    }

private:
    std::queue<std::shared_ptr<State<T>>> senders_;
    std::queue<std::shared_ptr<State<T>>> receivers_;
    bool closed_ = false;
    mutable std::mutex mtx_;
};
