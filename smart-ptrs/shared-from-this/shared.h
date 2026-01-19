#pragma once

#include "sw_fwd.h"  // Forward declaration
#include <cstddef>   // std::nullptr_t
#include <cstring>
#include <new>
#include <type_traits>
#include <utility>

#include <iostream>

struct ControlBlockBase {
    size_t shared_cnt = 1;
    size_t weak_cnt = 0;
    void IncRef() {
        ++shared_cnt;
    }
    void DecRef() {
        --shared_cnt;
    }

    void IncWeakRef() {
        ++weak_cnt;
    }
    void DecWeakRef() {
        --weak_cnt;
    }

    size_t GetCnt() {
        return shared_cnt;
    }

    bool MayDelete() {
        return shared_cnt == 0 && weak_cnt == 0;
    }

    bool MayRelease() {
        return shared_cnt == 0;
    }

    virtual void Release() = 0;

    virtual void* GetPtr() = 0;

    virtual ~ControlBlockBase() = default;
};

template <typename T>
struct ControlBlockDefault : ControlBlockBase {
    T* ptr;

    ControlBlockDefault(T* ptr) : ptr(ptr) {
    }

    void* GetPtr() override {
        return ptr;
    }

    void Release() override {
        delete ptr;
    }

    ~ControlBlockDefault() override = default;
};

template <typename T>
struct ControlBlockInline : ControlBlockBase {
    char object[sizeof(T)];
    bool released = false;

    template <typename... Args>
    ControlBlockInline(Args&&... args) {
        new (object) T(std::forward<Args>(args)...);
    }
    void* GetPtr() override {
        return object;
    }

    void Release() override {
        if (!released) {
            released = true;
            reinterpret_cast<T*>(object)->~T();
        }
    }

    ~ControlBlockInline() override {
        if (!released) {
            released = true;
            reinterpret_cast<T*>(object)->~T();
        }
    };
};

class ESFTBase {};

// Look for usage examples in tests
template <typename T>
class EnableSharedFromThis : public ESFTBase {
private:
    template <typename U>
    friend class SharedPtr;

    WeakPtr<T> weak_this_;

public:
    ~EnableSharedFromThis() = default;

    SharedPtr<T> SharedFromThis() {
        return SharedPtr(weak_this_);
    }
    SharedPtr<const T> SharedFromThis() const {
        return SharedPtr(weak_this_);
    }

    WeakPtr<T> WeakFromThis() noexcept {
        return WeakPtr(weak_this_);
    }
    WeakPtr<const T> WeakFromThis() const noexcept {
        return WeakPtr(weak_this_);
    }
};

// https://en.cppreference.com/w/cpp/memory/shared_ptr
template <typename T>
class SharedPtr {
public:
    template <typename U>
    void InitWeakThis(EnableSharedFromThis<U>* e) {
        if (!e->weak_this_.GetBlock()) {
            e->weak_this_ = *this;
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    SharedPtr() = default;
    SharedPtr(std::nullptr_t) : SharedPtr() {
    }

    template <class U>
    explicit SharedPtr(U* ptr) : ptr_(ptr), block_(new ControlBlockDefault<U>(ptr)) {
        if constexpr (std::is_convertible_v<U*, ESFTBase*>) {
            InitWeakThis(ptr_);
        }
    }

    explicit SharedPtr(T* ptr) : ptr_(ptr), block_(new ControlBlockDefault<T>(ptr)) {
        if constexpr (std::is_convertible_v<T*, ESFTBase*>) {
            InitWeakThis(ptr_);
        }
    }

    template <class U>
    SharedPtr(const SharedPtr<U>& other) : ptr_(other.Get()), block_(other.GetBlock()) {
        if (block_) {
            block_->IncRef();
        }
    }

    SharedPtr(const SharedPtr& other) : ptr_(other.Get()), block_(other.GetBlock()) {
        if (block_) {
            block_->IncRef();
        }
    }

    template <class U>
    SharedPtr(SharedPtr<U>&& other) : ptr_(other.Get()), block_(other.GetBlock()) {
        if (block_) {
            block_->IncRef();
        }
        other.Reset();
    }

    SharedPtr(SharedPtr&& other) : ptr_(other.Get()), block_(other.GetBlock()) {
        if (block_) {
            block_->IncRef();
        }
        other.Reset();
    }

    // Aliasing constructor
    // #8 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    template <typename Y>
    SharedPtr(const SharedPtr<Y>& other, T* ptr) : ptr_(ptr), block_(other.GetBlock()) {
        if (block_) {
            block_->IncRef();
        }
    }

    // Promote `WeakPtr`
    // #11 from https://en.cppreference.com/w/cpp/memory/shared_ptr/shared_ptr
    explicit SharedPtr(const WeakPtr<T>& other) {
        if (other.Expired()) {
            throw BadWeakPtr();
        }
        block_ = other.GetBlock();
        ptr_ = static_cast<T*>(block_->GetPtr());
        block_->IncRef();
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s
    template <typename U>
    SharedPtr& operator=(const SharedPtr<U>& other) {
        SharedPtr(other).Swap(*this);
        return *this;
    }
    SharedPtr& operator=(const SharedPtr& other) {
        SharedPtr(other).Swap(*this);
        return *this;
    }

    template <typename U>
    SharedPtr& operator=(SharedPtr<U>&& other) {
        SharedPtr(std::move(other)).Swap(*this);
        return *this;
    }

    SharedPtr& operator=(SharedPtr&& other) {
        SharedPtr(std::move(other)).Swap(*this);
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~SharedPtr() {
        if (block_) {
            block_->DecRef();
            if (block_->MayRelease()) {
                block_->Release();
            }
            if (!std::is_convertible_v<T*, ESFTBase*> && block_->MayDelete()) {
                delete block_;
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() {
        if (block_) {
            block_->DecRef();
            if (block_->MayRelease()) {
                block_->Release();
            }
            if (!std::is_convertible_v<T*, ESFTBase*> && block_->MayDelete()) {
                delete block_;
            }
            block_ = nullptr;
            ptr_ = nullptr;
        }
    }

    template <typename U>
    void Reset(U* ptr) {
        if (block_) {
            block_->DecRef();
            if (block_->MayRelease()) {
                block_->Release();
            }
            if (block_->MayDelete()) {
                delete block_;
            }
        }
        block_ = new ControlBlockDefault<U>(ptr);
        ptr_ = ptr;
    }
    void Reset(T* ptr) {
        if (block_) {
            block_->DecRef();
            if (block_->MayRelease()) {
                block_->Release();
            }
            if (block_->MayDelete()) {
                delete block_;
            }
        }
        block_ = new ControlBlockDefault<T>(ptr);
        ptr_ = ptr;
    }
    void Swap(SharedPtr& other) {
        std::swap(block_, other.block_);
        std::swap(ptr_, other.ptr_);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    ControlBlockBase* GetBlock() const {
        return block_;
    }

    T* Get() const {
        return ptr_;
    }

    T& operator*() const {
        return *ptr_;
    }
    T* operator->() const {
        return ptr_;
    }
    size_t UseCount() const {
        if (!block_) {
            return 0;
        }
        return block_->GetCnt();
    }
    explicit operator bool() const {
        return block_ != nullptr;
    }

private:
    template <typename U, typename... Args>
    friend SharedPtr<U> MakeShared(Args&&... args);

    template <typename U>
    friend class WeakPtr;

    SharedPtr(ControlBlockBase* block) : ptr_(static_cast<T*>(block->GetPtr())), block_(block) {
        if constexpr (std::is_convertible_v<T*, ESFTBase*>) {
            InitWeakThis(ptr_);
        }
    }
    T* ptr_ = nullptr;
    ControlBlockBase* block_ = nullptr;
};

template <typename T, typename U>
inline bool operator==(const SharedPtr<T>& left, const SharedPtr<U>& right) {
    return left.Get() == right.Get();
}

// Allocate memory only once
template <typename T, typename... Args>
SharedPtr<T> MakeShared(Args&&... args) {
    ControlBlockBase* block = new ControlBlockInline<T>(std::forward<Args>(args)...);
    return SharedPtr<T>(block);
}
