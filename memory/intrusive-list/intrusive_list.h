#pragma once

#include <algorithm>
#include <iterator>
#include <utility>

class ListHook {
public:
    ListHook(){};

    bool IsLinked() const {
        return prev_ != nullptr;
    };

    void Unlink() {
        prev_->next_ = next_;
        next_->prev_ = prev_;
        prev_ = nullptr;
        next_ = nullptr;
    }

    // Must unlink element from list
    ~ListHook() {
        if (IsLinked()) {
            Unlink();
        }
    }

    ListHook(const ListHook&) = delete;

private:
    ListHook* prev_ = nullptr;
    ListHook* next_ = nullptr;

    template <class T>
    friend class List;

    // that helper function might be useful
    void LinkBefore(ListHook* other) {
        prev_ = other->prev_;
        next_ = other;
        other->prev_->next_ = this;
        other->prev_ = this;
    }
};

template <typename T>
class List {
public:
    class Iterator {
        using IteratorTag = std::bidirectional_iterator_tag;

    public:
        typedef T value_type;
        typedef ptrdiff_t difference_type;
        typedef T* pointer;
        typedef T& reference;
        typedef IteratorTag iterator_category;

        Iterator(ListHook* ptr) : ptr_(ptr){};

        Iterator& operator++() {
            ptr_ = ptr_->next_;
            return *this;
        };
        Iterator operator++(int) {
            Iterator copy = *this;
            ptr_ = ptr_->next_;
            return copy;
        };

        T& operator*() const {
            return *static_cast<T*>(ptr_);
        };
        T* operator->() const {
            return static_cast<T*>(ptr_);
        };

        bool operator==(const Iterator& rhs) const {
            return ptr_ == rhs.ptr_;
        };
        bool operator!=(const Iterator& rhs) const {
            return ptr_ != rhs.ptr_;
        };

    private:
        ListHook* ptr_;
    };

    List() {
        dummy_.next_ = &dummy_;
        dummy_.prev_ = &dummy_;
    };
    List(const List&) = delete;
    List(List&& other) {
        dummy_ = std::move(other.dummy_);
        other.dummy_.prev_ = &other.dummy_;
        other.dummy_.next_ = &other.dummy_;
    }

    // must unlink all elements from list
    ~List() {
        while (!IsEmpty()) {
            PopBack();
        }
    }

    List& operator=(const List&) = delete;
    List& operator=(List&& other) {
        dummy_ = std::move(other.dummy_);
        other.dummy_.prev_ = &other.dummy_;
        other.dummy_.next_ = &other.dummy_;
        return *this;
    };

    bool IsEmpty() const {
        return dummy_.next_ == &dummy_;
    };
    // that method is allowed to be O(n)
    size_t Size() const {
        size_t sz = 0;
        ListHook* cur = dummy_.next_;

        while (cur != &dummy_) {
            ++sz;
            cur = cur->next_;
        }

        return sz;
    };

    // note that IntrusiveList doesn't own elements,
    // and never copies or moves T
    void PushBack(T* elem) {
        elem->LinkBefore(&dummy_);
    }
    void PushFront(T* elem) {
        elem->LinkBefore(dummy_.next_);
    }

    T& Front() {
        return *static_cast<T*>(dummy_.next_);
    }
    const T& Front() const {
        return *static_cast<const T*>(dummy_.next_);
    };

    T& Back() {
        return *static_cast<T*>(dummy_.prev_);
    }
    const T& Back() const {
        return *static_cast<const T*>(dummy_.prev_);
    };

    void PopBack() {
        Back().Unlink();
    }
    void PopFront() {
        Front().Unlink();
    }

    Iterator Begin() {
        return Iterator(&Front());
    }
    Iterator End() {
        return Iterator(&dummy_);
    }

    // complexity of this function must be O(1)
    Iterator IteratorTo(T* element) {
        return Iterator(element);
    }

private:
    ListHook dummy_;
};

template <typename T>
typename List<T>::Iterator begin(List<T>& list) {  // NOLINT
    return list.Begin();
}

template <typename T>
typename List<T>::Iterator end(List<T>& list) {  // NOLINT
    return list.End();
}
