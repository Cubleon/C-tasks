#include "find_subsets.h"
#include <algorithm>
#include <atomic>
#include <cstddef>
#include <cstdint>
#include <thread>
#include <cmath>
#include <unordered_map>
#include <vector>
#include <mutex>
#include <functional>
#include <stdexcept>
#include <utility>

std::mutex mtx;

struct alignas(64) Aligned {
    std::unordered_map<int64_t, int64_t> mp;
};

int64_t Pow3(size_t power) {
    int64_t res = 1;
    for (size_t i = 0; i < power; ++i) {
        res *= 3;
    }
    return res;
}

void WorkLeft(const std::vector<int64_t>& data, std::vector<std::pair<int64_t, int64_t>>& maps,
              int start, int end) {
    for (int64_t mask = start; mask < end; ++mask) {
        int64_t tmp = mask;
        int64_t diff = 0;
        int64_t i = 0;
        while (tmp > 0) {
            if (tmp % 3 == 1) {
                diff += data[i];
            } else if (tmp % 3 == 2) {
                diff -= data[i];
            }
            tmp /= 3;
            ++i;
        }
        maps.emplace_back(diff, mask);
    }
}

void WorkRight(const std::vector<std::pair<int64_t, int64_t>>& masks,
               const std::vector<int64_t>& data, int start, int end, Subsets& ans,
               std::atomic_bool& finish) {
    for (int64_t mask = start; mask < end; ++mask) {
        if (finish.load()) {
            return;
        }

        int64_t tmp = mask;
        int64_t diff = 0;
        int64_t i = 0;
        while (tmp > 0) {
            if (tmp % 3 == 1) {
                diff += data[data.size() / 2 + i];
            } else if (tmp % 3 == 2) {
                diff -= data[data.size() / 2 + i];
            }
            tmp /= 3;
            ++i;
        }

        if (finish.load()) {
            return;
        }

        auto found = std::lower_bound(
            masks.begin(), masks.end(), -diff,
            [](const std::pair<int64_t, int64_t>& a, int64_t v) { return a.first < v; });
        if (found != masks.end() && found->first == -diff) {
            int64_t mask_left = found->second;
            std::vector<size_t> s1;
            std::vector<size_t> s2;

            if (finish.load()) {
                return;
            }

            int64_t i = 0;
            while (mask_left > 0) {
                if (mask_left % 3 == 1) {
                    s1.emplace_back(i);
                } else if (mask_left % 3 == 2) {
                    s2.emplace_back(i);
                }
                ++i;
                mask_left /= 3;
            }

            if (finish.load()) {
                return;
            }

            i = 0;
            tmp = mask;
            while (tmp > 0) {
                if (tmp % 3 == 1) {
                    s1.emplace_back(data.size() / 2 + i);
                } else if (tmp % 3 == 2) {
                    s2.emplace_back(data.size() / 2 + i);
                }
                ++i;
                tmp /= 3;
            }

            if (s1.empty() || s2.empty()) {
                continue;
            }

            finish.store(true);
            mtx.lock();
            ans = Subsets(std::move(s1), std::move(s2), true);
            mtx.unlock();

            if (finish.load()) {
                return;
            }
        }
    }
}

Subsets FindEqualSumSubsets(const std::vector<int64_t>& data) {
    int64_t n = Pow3(data.size() / 2);
    int64_t r = Pow3(data.size() - data.size() / 2);

    std::atomic_bool finish = false;
    Subsets ans({}, {}, false);

    std::vector<std::thread> workers_left;

    std::vector<std::pair<int64_t, int64_t>> total;

    const int threads_cnt = std::thread::hardware_concurrency();
    std::vector<std::vector<std::pair<int64_t, int64_t>>> left(threads_cnt);

    int ops = (n - 1) / threads_cnt;
    int rm = (n - 1) % threads_cnt;

    int ind = 0;
    int64_t start = 1;
    int64_t end = start + ops + (rm > 0);
    while (ind < threads_cnt && end <= n) {
        workers_left.emplace_back(WorkLeft, std::ref(data), std::ref(left[ind]), start, end);
        --rm;
        start = end;
        end += ops + (rm > 0);
        ++ind;
    }

    for (int i = 0; i < ind; ++i) {
        workers_left[i].join();
    }

    for (int i = 0; i < ind; ++i) {
        for (const std::pair<int64_t, int64_t>& p : left[i]) {
            total.emplace_back(p);
        }
    }

    std::sort(total.begin(), total.end(), [](const auto& lhs, const auto& rhs) {
        if (lhs.first != rhs.first) {
            return lhs.first < rhs.first;
        }
        return lhs.second < rhs.second;
    });

    std::vector<std::thread> workers_right;

    ops = (r - 1) / threads_cnt;
    rm = (r - 1) % threads_cnt;

    ind = 0;
    start = 1;
    end = start + ops + (rm > 0);
    while (ind < threads_cnt && end <= r) {
        workers_right.emplace_back(WorkRight, std::ref(total), std::ref(data), start, end,
                                   std::ref(ans), std::ref(finish));
        --rm;
        start = end;
        end += ops + (rm > 0);
        ++ind;
    }

    for (int i = 0; i < ind; ++i) {
        workers_right[i].join();
    }

    if (ans.exists) {
        return ans;
    }

    return Subsets({}, {}, false);
}
