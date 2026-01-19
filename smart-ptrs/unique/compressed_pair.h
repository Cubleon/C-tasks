#pragma once

#include <type_traits>
#include <utility>

template <typename T, bool empty, bool diff>
class CompressedElem {};

template <typename T, bool diff>
class CompressedElem<T, false, diff> {
private:
    T value_;

public:
    CompressedElem() : value_(){};
    template <typename U>
    CompressedElem(U&& u) : value_(std::forward<U>(u)){};
    T& Get() {
        return value_;
    }
    const T& Get() const {
        return value_;
    }
};

template <typename T, bool diff>
class CompressedElem<T, true, diff> : T {
public:
    CompressedElem() = default;
    template <typename U>
    CompressedElem(U&&){};
    T& Get() {
        return *this;
    }
    const T& Get() const {
        return *this;
    }
};

// Me think, why waste time write lot code, when few code do trick.
template <typename F, typename S>
class CompressedPair : CompressedElem<F, std::is_empty_v<F> && !std::is_final_v<F>, false>,
                       CompressedElem<S, std::is_empty_v<S> && !std::is_final_v<S>, true> {
public:
    CompressedPair() {
    }

    CompressedPair(F&& first, const S& second)
        : First(std::forward<F>(first)), Second(std::forward<const S>(second)) {
    }

    CompressedPair(const F& first, S&& second)
        : First(std::forward<const F>(first)), Second(std::forward<S>(second)) {
    }

    CompressedPair(const F& first, const S& second)
        : First(std::forward<const F>(first)), Second(std::forward<const S>(second)) {
    }

    CompressedPair(F&& first, S&& second)
        : First(std::forward<F>(first)), Second(std::forward<S>(second)) {
    }

    F& GetFirst() {
        return First::Get();
    }

    const F& GetFirst() const {
        return First::Get();
    }

    S& GetSecond() {
        return Second::Get();
    }

    const S& GetSecond() const {
        return Second::Get();
    }

private:
    typedef CompressedElem<F, std::is_empty_v<F> && !std::is_final_v<F>, false> First;
    typedef CompressedElem<S, std::is_empty_v<S> && !std::is_final_v<S>, true> Second;
};
