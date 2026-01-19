#pragma once

#include <atomic>

struct RWSpinLock {
public:
    void LockRead() {
        while (true) {
            int val = atom_.load();
            if (val == 1) {
                continue;
            }
            if (atom_.compare_exchange_weak(val, val + 2)) {
                return;
            }
        }
    }

    void UnlockRead() {
        atom_.fetch_sub(2);
    }

    void LockWrite() {
        int expected = 0;
        while (!atom_.compare_exchange_weak(expected, 1)) {
            expected = 0;
        }
    }

    void UnlockWrite() {
        atom_.store(0);
    }

private:
    std::atomic<int> atom_ = 0;
};
