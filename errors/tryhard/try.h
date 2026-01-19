#pragma once

#include <cstring>
#include <exception>
#include <stdexcept>
#include <type_traits>

class TryBase {
protected:
    std::exception_ptr ex_ptr_ = nullptr;
    TryBase() = default;

    TryBase(const std::exception& e)
        : ex_ptr_(std::make_exception_ptr(std::runtime_error(e.what()))) {
    }

    TryBase(std::exception_ptr ex) : ex_ptr_(ex) {
    }

public:
    void Throw() {
        if (ex_ptr_) {
            std::rethrow_exception(ex_ptr_);
        }

        throw std::runtime_error("No exception");
    }
    bool IsFailed() {
        return ex_ptr_ != nullptr;
    }
};

template <class T>
class Try : public TryBase {
private:
    T value_;
    bool is_empty_ = true;

public:
    Try() = default;
    Try(const std::exception& e) : TryBase(e) {
    }
    Try(const T& value) : value_(value), is_empty_(false) {
    }
    Try(std::exception_ptr ex) : TryBase(ex) {
    }

    const T& Value() const {
        if (ex_ptr_) {
            std::rethrow_exception(ex_ptr_);
        }

        if (is_empty_) {
            throw std::runtime_error("Object is empty");
        }

        return value_;
    }
};

template <>
class Try<void> : public TryBase {
public:
    Try() = default;
    Try(const std::exception& e) : TryBase(e) {
    }
    Try(std::exception_ptr ex) : TryBase(ex) {
    }
};

template <class Function, class... Args>
auto TryRun(Function func, Args... args) {
    using ReturnType = decltype(func(args...));
    try {
        if constexpr (std::is_same_v<ReturnType, void>) {
            func(args...);
            return Try<void>();
        } else {
            return Try<ReturnType>(func(args...));
        }
    } catch (const char* err_msg) {
        return Try<ReturnType>(std::make_exception_ptr(std::runtime_error(err_msg)));
    } catch (int err) {
        return Try<ReturnType>(std::make_exception_ptr(std::runtime_error(strerror(err))));
    } catch (const std::exception& e) {
        return Try<ReturnType>(std::current_exception());
    } catch (...) {
        return Try<ReturnType>(std::make_exception_ptr(std::runtime_error("Unknown exception")));
    }
}
