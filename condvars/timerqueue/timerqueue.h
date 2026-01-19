#pragma once

#include <mutex>
#include <condition_variable>
#include <chrono>
#include <map>
#include <set>

template <class T>
class TimerQueue {
public:
    using Clock = std::chrono::system_clock;
    using TimePoint = Clock::time_point;

public:
    void Add(const T& item, TimePoint at) {
        std::unique_lock<std::mutex> lock(mtx_);
        queue_.insert({at, item});

        cond_.notify_one();
    }

    T Pop() {
        std::unique_lock<std::mutex> lock(mtx_);

        if (queue_.empty()) {
            cond_.wait(lock);
        }
        cond_.wait_until(lock, queue_.begin()->first);

        T res = queue_.begin()->second;
        queue_.erase(queue_.begin());

        return res;
    }

private:
    std::set<std::pair<TimePoint, T>> queue_;
    mutable std::mutex mtx_;
    std::condition_variable cond_;
};
