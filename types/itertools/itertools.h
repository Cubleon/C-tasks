#pragma once

#include <utility>
#include <vector>

template <class Iterator>
class IteratorRange {
public:
    typedef Iterator const_iterator;
    typedef Iterator iterator;
    typedef Iterator::value_type value_type;

    IteratorRange(Iterator begin, Iterator end) : begin_(begin), end_(end) {
    }

    Iterator begin() const {  // NOLINT
        return begin_;
    }

    Iterator end() const {  // NOLINT
        return end_;
    }

private:
    Iterator begin_, end_;
};

class IteratorInt {
public:
    typedef int value_type;
    IteratorInt(long long data, long long step) : data_(data), step_(step) {
    }

    IteratorInt& operator++() {
        data_ += step_;
        return *this;
    };

    long long operator*() const {
        return data_;
    };

    bool operator!=(const IteratorInt& rhs) const {
        return data_ < rhs.data_;
    };

private:
    long long data_;
    long long step_;
};

template <class T, class U>
class IteratorZip {
public:
    typedef std::pair<typename T::value_type, typename U::value_type> value_type;
    IteratorZip(T::const_iterator it_first, U::const_iterator it_second)
        : it_first_(it_first), it_second_(it_second) {
    }

    IteratorZip& operator++() {
        ++it_first_;
        ++it_second_;
        return *this;
    };

    std::pair<typename T::value_type, typename U::value_type> operator*() const {
        return {*it_first_, *it_second_};
    };

    bool operator!=(const IteratorZip& rhs) const {
        return it_first_ != rhs.it_first_ || it_first_ != rhs.it_first_;
    };

    T::const_iterator it_first_;
    U::const_iterator it_second_;
};

IteratorRange<IteratorInt> Range(long long to) {
    return IteratorRange<IteratorInt>(IteratorInt(0, 1), IteratorInt(to, 0));
}

IteratorRange<IteratorInt> Range(long long from, long long to) {
    return IteratorRange<IteratorInt>(IteratorInt(from, 1), IteratorInt(to, 0));
}

IteratorRange<IteratorInt> Range(long long from, long long to, long long step) {
    return IteratorRange<IteratorInt>(IteratorInt(from, step), IteratorInt(to, 0));
}

template <class T, class U>
IteratorRange<IteratorZip<T, U>> Zip(const T& first, const U& second) {
    return IteratorRange<IteratorZip<T, U>>(IteratorZip<T, U>(first.begin(), second.begin()),
                                            IteratorZip<T, U>(first.end(), second.end()));
}

template <class T>
std::vector<IteratorRange<typename T::const_iterator>> Group(const T& seq) {
    if (seq.begin() == seq.end()) {
        return {};
    }
    std::vector<IteratorRange<typename T::const_iterator>> res;
    typename T::const_iterator bg = seq.begin();
    typename T::value_type common_val = *bg;

    for (auto it = seq.begin(); it != seq.end(); ++it) {
        if (*it != common_val) {
            res.emplace_back(bg, it);
            common_val = *it;
            bg = it;
        }
    }

    res.emplace_back(bg, seq.end());

    return res;
}