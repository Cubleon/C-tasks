#include "is_prime.h"
#include <atomic>
#include <cmath>
#include <algorithm>
#include <cstddef>
#include <thread>
#include <vector>

void Run(uint64_t x, int offset, int step, std::atomic<bool>& res) {
    uint64_t root = sqrt(x);
    auto bound = std::min(root + 6, x);

    for (auto i = 2ull + offset; i < bound; i += step) {
        if (x % i == 0) {
            res.store(false);
        }
        if (!res.load()) {
            break;
        }
    }
}

bool IsPrime(uint64_t x) {
    std::atomic<bool> res = true;

    if (x <= 1) {
        return false;
    }

    const int threads = std::thread::hardware_concurrency();

    std::vector<std::thread> ths(threads);

    for (int i = 0; i < threads; ++i) {
        ths[i] = std::thread(Run, x, i, threads, std::ref(res));
    }

    for (int i = 0; i < threads; ++i) {
        ths[i].join();
    }

    return res.load();
}
