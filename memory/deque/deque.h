#pragma once

#include <cstddef>
#include <cstring>
#include <initializer_list>
#include <algorithm>
#include <utility>

class Deque {
public:
    Deque() = default;
    Deque(const Deque& rhs) {
        blocks_ = new int*[rhs.capacity_];
        allocated_ = new bool[rhs.capacity_];

        for (int i = 0; i < rhs.capacity_; ++i) {
            allocated_[i] = rhs.allocated_[i];
            if (allocated_[i]) {
                blocks_[i] = new int[block_capacity_];
                memcpy(blocks_[i], rhs.blocks_[i], block_capacity_ * sizeof(int));
            }
        }

        front_ = rhs.front_;
        front_i_ = rhs.front_i_;
        back_ = rhs.back_;
        back_i_ = rhs.back_i_;
        blocks_count_ = rhs.blocks_count_;
        size_ = rhs.size_;
        capacity_ = rhs.capacity_;
    }

    Deque& operator=(const Deque& rhs) {
        if (&rhs != this) {
            blocks_ = new int*[rhs.capacity_];
            allocated_ = new bool[rhs.capacity_];

            for (int i = 0; i < rhs.capacity_; ++i) {
                allocated_[i] = rhs.allocated_[i];
                if (allocated_[i]) {
                    blocks_[i] = new int[block_capacity_];
                    memcpy(blocks_[i], rhs.blocks_[i], block_capacity_ * sizeof(int));
                }
            }

            front_ = rhs.front_;
            front_i_ = rhs.front_i_;
            back_ = rhs.back_;
            back_i_ = rhs.back_i_;
            blocks_count_ = rhs.blocks_count_;
            size_ = rhs.size_;
            capacity_ = rhs.capacity_;
        }

        return *this;
    }

    Deque(Deque&& rhs) {
        blocks_ = rhs.blocks_;
        allocated_ = rhs.allocated_;
        front_ = rhs.front_;
        front_i_ = rhs.front_i_;
        back_ = rhs.back_;
        back_i_ = rhs.back_i_;
        blocks_count_ = rhs.blocks_count_;
        size_ = rhs.size_;
        capacity_ = rhs.capacity_;

        rhs.blocks_ = nullptr;
        rhs.allocated_ = nullptr;
        rhs.front_ = 0;
        rhs.front_i_ = 0;
        rhs.back_ = -1;
        rhs.back_i_ = 0;
        rhs.blocks_count_ = 0;
        rhs.size_ = 0;
        rhs.capacity_ = 0;
    }

    Deque& operator=(Deque&& rhs) {
        blocks_ = rhs.blocks_;
        allocated_ = rhs.allocated_;
        front_ = rhs.front_;
        front_i_ = rhs.front_i_;
        back_ = rhs.back_;
        back_i_ = rhs.back_i_;
        blocks_count_ = rhs.blocks_count_;
        size_ = rhs.size_;
        capacity_ = rhs.capacity_;

        rhs.blocks_ = nullptr;
        rhs.allocated_ = nullptr;
        rhs.front_ = 0;
        rhs.front_i_ = 0;
        rhs.back_ = -1;
        rhs.back_i_ = 0;
        rhs.blocks_count_ = 0;
        rhs.size_ = 0;
        rhs.capacity_ = 0;

        return *this;
    }

    explicit Deque(size_t size) {
        for (size_t i = 0; i < size; ++i) {
            PushBack(0);
        }
    }

    Deque(std::initializer_list<int> list) {
        for (int el : list) {
            PushBack(el);
        }
    }

    ~Deque() {
        for (int i = 0; i < capacity_; ++i) {
            if (allocated_[i]) {
                delete[] blocks_[i];
            }
        }
        delete[] allocated_;
        delete[] blocks_;
    }

    void Swap(Deque& rhs) {
        std::swap(blocks_, rhs.blocks_);
        std::swap(allocated_, rhs.allocated_);
        std::swap(front_, rhs.front_);
        std::swap(front_i_, rhs.front_i_);
        std::swap(back_, rhs.back_);
        std::swap(back_i_, rhs.back_i_);
        std::swap(blocks_count_, rhs.blocks_count_);
        std::swap(size_, rhs.size_);
        std::swap(capacity_, rhs.capacity_);
    }

    void Reallocate() {
        int** new_blocks;
        bool* new_allocated;
        if (capacity_ == 0) {
            new_blocks = new int*[2];
            new_allocated = new bool[2];
            new_allocated[0] = false;
            new_allocated[1] = false;
            capacity_ = 2;
        } else {
            new_blocks = new int*[capacity_ * 2];
            new_allocated = new bool[capacity_ * 2];
            for (int i = 0; i < capacity_ * 2; ++i) {
                new_allocated[i] = false;
            }

            if (front_ <= back_) {
                for (int i = front_; i <= back_; ++i) {
                    new_allocated[i] = true;
                    new_blocks[i] = blocks_[i];
                }
            } else {
                for (int i = front_; i < capacity_; ++i) {
                    new_allocated[capacity_ + i] = true;
                    new_blocks[capacity_ + i] = blocks_[i];
                }
                for (int i = 0; i <= back_; ++i) {
                    new_allocated[i] = true;
                    new_blocks[i] = blocks_[i];
                }
                front_ += capacity_;
            }

            capacity_ *= 2;
        }
        blocks_ = new_blocks;
        allocated_ = new_allocated;
    }

    void PushBack(int value) {
        if (back_i_ == 0) {

            if (blocks_count_ == capacity_) {
                Reallocate();
            }
            back_ = (capacity_ + back_ + 1) % capacity_;
            back_i_ = 0;
            if (!allocated_[back_]) {
                blocks_[back_] = new int[block_capacity_];
                allocated_[back_] = true;
                ++blocks_count_;
            }

            blocks_[back_][back_i_] = value;

        } else {
            blocks_[(back_ + capacity_) % capacity_][back_i_] = value;
        }
        back_i_ = (back_i_ + 1) % block_capacity_;
        ++size_;
    }

    void PopBack() {
        if (back_i_ == 1) {
            back_i_ = 0;
            back_ = (capacity_ + back_ - 1) % capacity_;
            --blocks_count_;
        } else {
            back_i_ = (block_capacity_ + back_i_ - 1) % block_capacity_;
        }
        --size_;
    }

    void PushFront(int value) {
        if (front_i_ == 0) {
            if (blocks_count_ == capacity_) {
                Reallocate();
            }

            front_ = (capacity_ + (front_ - 1)) % capacity_;
            front_i_ = block_capacity_;

            if (!allocated_[front_]) {
                blocks_[front_] = new int[block_capacity_];
                allocated_[front_] = true;
                ++blocks_count_;
            }

            blocks_[front_][front_i_ - 1] = value;
        } else {
            blocks_[front_][front_i_ - 1] = value;
        }
        --front_i_;
        ++size_;
    }

    void PopFront() {
        if (front_i_ == block_capacity_ - 1) {
            front_i_ = 0;
            front_ = (front_ + 1) % capacity_;
            --blocks_count_;
        } else {
            ++front_i_;
        }
        --size_;
    }

    int& operator[](size_t ind) {
        size_t tail = (block_capacity_ - front_i_) % block_capacity_;
        if (ind < tail) {
            return blocks_[front_][front_i_ + ind];
        }
        ind -= tail;
        return blocks_[(front_ + (tail != 0) + ind / block_capacity_) % capacity_]
                      [ind % block_capacity_];
    }

    int operator[](size_t ind) const {
        size_t tail = (block_capacity_ - front_i_) % block_capacity_;
        if (ind < tail) {
            return blocks_[front_][front_i_ + ind];
        }
        ind -= tail;
        return blocks_[(front_ + (tail != 0) + ind / block_capacity_) % capacity_]
                      [ind % block_capacity_];
    }

    size_t Size() const {
        return size_;
    }

    void Clear() {
        while (size_ > 0) {
            PopBack();
        }
    }

private:
    const int block_capacity_ = 128;
    int** blocks_ = nullptr;
    bool* allocated_ = nullptr;
    int front_ = 0;
    int front_i_ = 0;
    int back_ = -1;
    int back_i_ = 0;
    int blocks_count_ = 0;
    int size_ = 0;
    int capacity_ = 0;
};
