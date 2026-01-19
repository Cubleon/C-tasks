#include "lru_cache.h"

LruCache::LruCache(size_t max_size) : max_size_(max_size) {
}

void LruCache::Set(const std::string& key, const std::string& value) {
    used_.push_front(key);
    ++in_used_[key];

    cache_[key] = value;

    if (cache_.size() > max_size_) {
        while (in_used_[used_.back()] > 1) {
            --in_used_[used_.back()];
            used_.pop_back();
        }
        in_used_[used_.back()] = 0;
        cache_.erase(used_.back());
        used_.pop_back();
    }
}

bool LruCache::Get(const std::string& key, std::string* value) {
    if (cache_.contains(key)) {
        *value = cache_[key];
        ++in_used_[key];
        used_.push_front(key);
        return true;
    }

    return false;
}