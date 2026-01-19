#pragma once

#include <cstddef>
#include <mutex>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>
#include <list>
#include <atomic>

template <class K, class V, class Hash = std::hash<K>>
class ConcurrentHashMap {
public:
    ConcurrentHashMap(const Hash& hasher = Hash()) : ConcurrentHashMap(kUndefinedSize, hasher) {
    }

    explicit ConcurrentHashMap(int expected_size, const Hash& hasher = Hash())
        : ConcurrentHashMap(expected_size, kDefaultConcurrencyLevel, hasher) {
    }

    ConcurrentHashMap(int expected_size, int expected_threads_count, const Hash& hasher = Hash())
        : mtxs_(expected_threads_count),
          hash_table_(std::max(expected_threads_count,
                               expected_size / expected_threads_count * expected_threads_count)),
          hasher_(hasher),
          locks_cnt_(expected_threads_count),
          capacity_(std::max(expected_threads_count,
                             expected_size / expected_threads_count * expected_threads_count)) {
    }

    bool Insert(const K& key, const V& value) {
        if (sz_.load() >= capacity_ - 1) {
            Rehash();
        }

        size_t hash = hasher_(key);
        std::lock_guard<std::mutex> lock(mtxs_[hash % locks_cnt_]);
        for (const std::pair<K, V>& val : hash_table_[hash % capacity_]) {
            if (val.first == key) {
                return false;
            }
        }

        hash_table_[hash % capacity_].emplace_back(key, value);
        sz_.fetch_add(1);

        return true;
    }

    void Rehash() {
        std::lock_guard<std::mutex> lock(global_);
        std::vector<std::unique_lock<std::mutex>> locks;
        locks.reserve(locks_cnt_);
        for (size_t i = 0; i < locks_cnt_; ++i) {
            locks.emplace_back(mtxs_[i], std::defer_lock);
        }
        for (size_t i = 0; i < locks_cnt_; ++i) {
            locks[i].lock();
        }
        std::vector<std::vector<std::pair<K, V>>> new_hash_table(2 * capacity_);

        capacity_.fetch_add(capacity_.load());
        for (size_t i = 0; i < capacity_ / 2; ++i) {
            for (const std::pair<K, V>& val : hash_table_[i]) {
                size_t ind = hasher_(val.first) % capacity_;
                new_hash_table[ind].push_back(val);
            }
        }
        hash_table_ = std::move(new_hash_table);
        for (int i = static_cast<int>(locks_cnt_) - 1; i >= 0; --i) {
            locks[i].unlock();
        }
    }

    bool Erase(const K& key) {
        size_t hash = hasher_(key);
        std::lock_guard<std::mutex> lock(mtxs_[hash % locks_cnt_]);
        for (auto it = hash_table_[hash % capacity_].begin();
             it != hash_table_[hash % capacity_].end(); ++it) {
            if (it->first == key) {
                hash_table_[hash % capacity_].erase(it);
                sz_.fetch_sub(1);
                return true;
            }
        }

        return false;
    }

    void Clear() {
        std::lock_guard<std::mutex> lock(global_);
        std::vector<std::unique_lock<std::mutex>> locks;
        locks.reserve(locks_cnt_);
        for (size_t i = 0; i < locks_cnt_; ++i) {
            locks.emplace_back(mtxs_[i], std::defer_lock);
        }

        for (size_t i = 0; i < locks_cnt_; ++i) {
            locks[i].lock();
        }

        for (size_t i = 0; i < capacity_; ++i) {
            hash_table_[i].clear();
        }

        sz_.store(0);
        for (int i = locks_cnt_ - 1; i >= 0; --i) {
            locks[i].unlock();
        }
    }

    std::pair<bool, V> Find(const K& key) const {
        size_t hash = hasher_(key);
        std::lock_guard<std::mutex> lock(mtxs_[hash % locks_cnt_]);

        for (const std::pair<K, V>& val : hash_table_[hash % capacity_]) {
            if (val.first == key) {
                return {true, val.second};
            }
        }

        return {false, V()};
    }

    const V At(const K& key) const {
        size_t hash = hasher_(key);
        std::lock_guard<std::mutex> lock(mtxs_[hash % locks_cnt_]);

        for (const std::pair<K, V>& val : hash_table_[hash % capacity_]) {
            if (val.first == key) {
                return val.second;
            }
        }

        throw std::out_of_range("");
    }

    size_t Size() const {
        return sz_.load();
    }

    static const int kDefaultConcurrencyLevel;
    static const int kUndefinedSize;

private:
    mutable std::vector<std::mutex> mtxs_;
    mutable std::mutex global_;
    std::vector<std::vector<std::pair<K, V>>> hash_table_;
    Hash hasher_;
    std::atomic<size_t> sz_ = 0;
    size_t locks_cnt_ = 0;
    std::atomic<size_t> capacity_ = 0;
};

template <class K, class V, class Hash>
const int ConcurrentHashMap<K, V, Hash>::kDefaultConcurrencyLevel = 8;

template <class K, class V, class Hash>
const int ConcurrentHashMap<K, V, Hash>::kUndefinedSize = -1;
