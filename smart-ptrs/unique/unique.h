#pragma once

#include "compressed_pair.h"

#include <cstddef>  // std::nullptr_t
#include <type_traits>
#include <utility>

template <typename T>
struct Slug {
    Slug() = default;

    template <typename U>
    Slug(const Slug<U>&) {
    }

    template <typename U>
    Slug& operator=(const Slug<U>&) {
        return *this;
    }

    void operator()(T* ptr) {
        delete ptr;
    }
};

template <typename T>
struct Slug<T[]> {
    Slug() = default;

    template <typename U>
    Slug(const Slug<U[]>&) {
    }

    template <typename U>
    Slug& operator=(const Slug<U[]>&) {
        return *this;
    }

    void operator()(T* ptr) {
        delete[] ptr;
    }
};

// Primary template
template <typename T, typename Deleter = Slug<T>>
class UniquePtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) : cp_(ptr, Deleter()) {
    }
    UniquePtr(T* ptr, Deleter deleter) : cp_(ptr, std::forward<Deleter>(deleter)) {
    }

    UniquePtr(UniquePtr&& other) noexcept
        : cp_(other.Release(), std::forward<Deleter>(other.GetDeleter())) {
    }

    template <typename U, typename D>
    UniquePtr(UniquePtr<U, D>&& other) noexcept
        : cp_(other.Release(), std::forward<D>(other.GetDeleter())) {
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    template <typename U, typename D>
    UniquePtr& operator=(UniquePtr<U, D>&& other) noexcept {
        Reset(other.Release());
        cp_.GetSecond() = std::forward<D>(other.GetDeleter());

        return *this;
    }

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        Reset(other.Release());
        cp_.GetSecond() = std::forward<Deleter>(other.GetDeleter());

        return *this;
    }

    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        GetDeleter()(Get());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() {
        T* ptr_copy = Get();
        cp_.GetFirst() = nullptr;
        return ptr_copy;
    }
    void Reset(T* ptr = nullptr) {
        T* ptr_copy = Get();
        cp_.GetFirst() = ptr;
        GetDeleter()(ptr_copy);
    }
    void Swap(UniquePtr& other) {
        std::swap(cp_, other.cp_);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return cp_.GetFirst();
    }
    Deleter& GetDeleter() {
        return cp_.GetSecond();
    }
    const Deleter& GetDeleter() const {
        return cp_.GetSecond();
    }
    explicit operator bool() const {
        return cp_.GetFirst() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    std::add_lvalue_reference_t<T> operator*() const {
        return *cp_.GetFirst();
    }
    T* operator->() const {
        return cp_.GetFirst();
    }

private:
    CompressedPair<T*, Deleter> cp_;
};

// Specialization for arrays
template <typename T, typename Deleter>
class UniquePtr<T[], Deleter> {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    explicit UniquePtr(T* ptr = nullptr) : cp_(ptr, Deleter()) {
    }
    UniquePtr(T* ptr, Deleter deleter) : cp_(ptr, std::forward<Deleter>(deleter)) {
    }

    UniquePtr(UniquePtr&& other) noexcept
        : cp_(other.Release(), std::forward<Deleter>(other.GetDeleter())) {
    }

    template <typename U, typename D>
    UniquePtr(UniquePtr<U, D>&& other) noexcept
        : cp_(other.Release(), std::forward<D>(other.GetDeleter())) {
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s

    template <typename U, typename D>
    UniquePtr& operator=(UniquePtr<U, D>&& other) noexcept {
        Reset(other.Release());
        cp_.GetSecond() = std::forward<D>(other.GetDeleter());

        return *this;
    }

    UniquePtr& operator=(UniquePtr&& other) noexcept {
        Reset(other.Release());
        cp_.GetSecond() = std::forward<Deleter>(other.GetDeleter());

        return *this;
    }

    UniquePtr& operator=(std::nullptr_t) {
        Reset();
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~UniquePtr() {
        GetDeleter()(Get());
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    T* Release() {
        T* ptr_copy = Get();
        cp_.GetFirst() = nullptr;
        return ptr_copy;
    }
    void Reset(T* ptr = nullptr) {
        T* ptr_copy = Get();
        cp_.GetFirst() = ptr;
        GetDeleter()(ptr_copy);
    }
    void Swap(UniquePtr& other) {
        std::swap(cp_, other.cp_);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    T* Get() const {
        return cp_.GetFirst();
    }
    Deleter& GetDeleter() {
        return cp_.GetSecond();
    }
    const Deleter& GetDeleter() const {
        return cp_.GetSecond();
    }
    explicit operator bool() const {
        return cp_.GetFirst() != nullptr;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Single-object dereference operators

    std::add_lvalue_reference_t<T> operator*() const {
        return *cp_.GetFirst();
    }
    T* operator->() const {
        return cp_.GetFirst();
    }

    T& operator[](size_t i) {
        return Get()[i];
    }

private:
    CompressedPair<T*, Deleter> cp_;
};
