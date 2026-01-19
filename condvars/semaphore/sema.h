#pragma once

#include <mutex>
#include <condition_variable>
#include <queue>
#include <set>
#include <thread>

class DefaultCallback {
public:
    void operator()(int& value) {
        --value;
    }
};

class Semaphore {
public:
    Semaphore(int count) : count_(count) {
    }

    void Leave() {
        std::unique_lock<std::mutex> lock(mutex_);
        ++count_;
        cv_.notify_all();
    }

    template <class Func>
    void Enter(Func callback) {
        std::unique_lock<std::mutex> lock(mutex_);
        threads_.push(std::this_thread::get_id());
        while (!count_ && std::this_thread::get_id() != threads_.front()) {
            cv_.wait(lock);
        }
        threads_.pop();
        callback(count_);
    }

    void Enter() {
        DefaultCallback callback;
        Enter(callback);
    }

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<std::thread::id> threads_;
    int count_ = 0;
};
