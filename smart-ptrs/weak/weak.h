#pragma once

#include "sw_fwd.h"  // Forward declaration
#include "shared.h"

// https://en.cppreference.com/w/cpp/memory/weak_ptr
template <typename T>
class WeakPtr {
public:
    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Constructors

    WeakPtr() = default;

    WeakPtr(const WeakPtr& other) : block_(other.GetBlock()) {
        if (block_) {
            block_->IncWeakRef();
        }
    }

    template <typename U>
    WeakPtr(const WeakPtr<U>& other) : block_(other.GetBlock()) {
        if (block_) {
            block_->IncWeakRef();
        }
    }

    WeakPtr(WeakPtr&& other) : block_(other.GetBlock()) {
        if (block_) {
            block_->IncWeakRef();
        }
        other.Reset();
    }

    template <typename U>
    WeakPtr(WeakPtr<U>&& other) : block_(other.GetBlock()) {
        if (block_) {
            block_->IncWeakRef();
        }
        other.Reset();
    }

    // Demote `SharedPtr`
    // #2 from https://en.cppreference.com/w/cpp/memory/weak_ptr/weak_ptr
    WeakPtr(const SharedPtr<T>& other) : block_(other.GetBlock()) {
        if (block_) {
            block_->IncWeakRef();
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // `operator=`-s
    template <typename U>
    WeakPtr& operator=(const SharedPtr<T>& other) {
        block_ = other.GetBlock();
        block_->IncWeakRef();

        return *this;
    }

    WeakPtr& operator=(const WeakPtr& other) {
        WeakPtr(other).Swap(*this);
        return *this;
    }
    template <typename U>
    WeakPtr& operator=(const WeakPtr<U>& other) {
        WeakPtr(other).Swap(*this);
        return *this;
    }
    WeakPtr& operator=(WeakPtr&& other) {
        WeakPtr(std::move(other)).Swap(*this);
        return *this;
    }
    template <typename U>
    WeakPtr& operator=(WeakPtr<U>&& other) {
        WeakPtr(std::move(other)).Swap(*this);
        return *this;
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Destructor

    ~WeakPtr() {
        if (block_) {
            block_->DecWeakRef();
            if (block_->MayDelete()) {
                delete block_;
            }
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Modifiers

    void Reset() {
        if (block_) {
            block_->DecWeakRef();
            if (block_->MayDelete()) {
                delete block_;
            }
            block_ = nullptr;
        }
    }
    void Swap(WeakPtr& other) {
        std::swap(block_, other.block_);
    }

    ////////////////////////////////////////////////////////////////////////////////////////////////
    // Observers

    ControlBlockBase* GetBlock() const {
        return block_;
    }

    size_t UseCount() const {
        if (!block_) {
            return 0;
        }
        return block_->GetCnt();
    }
    bool Expired() const {
        if (block_) {
            return block_->GetCnt() == 0;
        }
        return true;
    }
    SharedPtr<T> Lock() const {
        if (block_ && !Expired()) {
            block_->IncRef();
            return SharedPtr<T>(block_);
        }
        return SharedPtr<T>();
    }

private:
    ControlBlockBase* block_ = nullptr;
};
