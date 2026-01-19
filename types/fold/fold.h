#pragma once

#include <cstddef>
#include <vector>
struct Sum {
    int operator()(int a, int b) {
        return a + b;
    }
};

struct Prod {
    int operator()(int a, int b) {
        return a * b;
    }
};

struct Concat {
    std::vector<int> operator()(const std::vector<int>& a, const std::vector<int>& b) {
        std::vector<int> res;
        for (size_t i = 0; i < a.size(); ++i) {
            res.emplace_back(a[i]);
        }
        for (size_t i = 0; i < b.size(); ++i) {
            res.emplace_back(b[i]);
        }

        return res;
    }
};

template <class Iterator, class T, class BinaryOp>
T Fold(Iterator first, Iterator last, T init, BinaryOp func) {
    T res = init;
    for (Iterator it = first; it != last; ++it) {
        res = func(res, *it);
    }

    return res;
}

class Length {
private:
    int* cnt_;

public:
    Length(int* cnt) : cnt_(cnt) {
    }
    template <class T>
    T operator()(T, T) {
        ++*cnt_;
        return T();
    }
};
