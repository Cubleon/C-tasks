#pragma once
#include <condition_variable>
#include <mutex>

class RWLock {
public:
    template <class Func>
    void Read(Func func) {
        std::unique_lock<std::mutex> lock(global_);
        while (writer_) {
            cond_.wait(lock);
        }
        ++active_readers_;
        lock.unlock();

        try {
            func();
        } catch (...) {
            lock.lock();
            --active_readers_;
            cond_.notify_one();
            throw;
        }

        lock.lock();
        --active_readers_;
        cond_.notify_one();
    }

    template <class Func>
    void Write(Func func) {
        std::unique_lock<std::mutex> lock(global_);
        while (active_readers_) {
            cond_.wait(lock);
        }
        writer_ = true;
        func();
        writer_ = false;
        cond_.notify_all();
    }

private:
    std::mutex global_;
    std::condition_variable cond_;
    int active_readers_ = 0;
    bool writer_ = false;
};
