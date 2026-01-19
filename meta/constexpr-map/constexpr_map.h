#pragma once

#include <stdexcept>
#include <utility>

template <class K, class V, int MaxSize = 8>
class ConstexprMap {
private:
    std::pair<K, V> map_[MaxSize];
    size_t end_ = 0;

public:
    constexpr ConstexprMap() = default;

    constexpr V& operator[](const K& key) {
        std::pair<K, V> elem(key, V());
        map_[end_] = elem;
        return map_[end_++].second;
    }

    constexpr const V& operator[](const K& key) const {
        for (size_t i = 0; i < end_; ++i) {
            if (map_[i].first == key) {
                return map_[i].second;
            }
        }
        return map_[0].second;
    }

    constexpr bool Erase(const K& key) {
        size_t ind = MaxSize;
        for (size_t i = 0; i < end_; ++i) {
            if (map_[i].first == key) {
                ind = i;
            }
        }
        if (ind == MaxSize) {
            return false;
        }

        for (size_t i = ind; i < end_ - 1; ++i) {
            map_[i] = map_[i + 1];
        }
        --end_;

        return true;
    }

    constexpr bool Find(const K& key) const {
        for (size_t i = 0; i < end_; ++i) {
            if (map_[i].first == key) {
                return true;
            }
        }
        return false;
    }

    constexpr size_t Size() const {
        return end_;
    }

    constexpr std::pair<K, V>& GetByIndex(size_t pos) {
        return map_[pos];
    }

    constexpr const std::pair<K, V>& GetByIndex(size_t pos) const {
        return map_[pos];
    }
};
