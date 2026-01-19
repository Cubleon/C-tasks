#pragma once

#include <cstddef>
#include <thread>
#include <vector>
#include <iostream>

template <class RandomAccessIterator, class T, class Func>
void Solve(RandomAccessIterator first, RandomAccessIterator last, T* res, int i, Func func) {
    T cur_value(*first++);

    while (first != last) {
        cur_value = func(cur_value, *first++);
    }
    res[i] = cur_value;
}

template <class RandomAccessIterator, class T, class Func>
T Reduce(RandomAccessIterator first, RandomAccessIterator last, const T& initial_value, Func func) {
    const int threads = std::thread::hardware_concurrency();

    std::vector<std::thread> ths(threads);
    T res[8];

    int ops = (last - first) / threads;
    int rem = (last - first) % threads;

    auto cur_bg = first;
    auto cur_end = cur_bg + ops + (rem > 0);
    int ind = 0;
    while (ind < threads && cur_bg != last) {
        ths[ind] =
            std::thread(Solve<RandomAccessIterator, T, Func>, cur_bg, cur_end, res, ind, func);
        --rem;
        cur_bg = cur_end;
        cur_end = cur_bg + ops + (rem > 0);
        ++ind;
    }

    for (int i = 0; i < ind; ++i) {
        ths[i].join();
    }

    T ans = initial_value;
    for (int i = 0; i < ind; ++i) {
        ans = func(ans, res[i]);
    }

    return ans;
}
