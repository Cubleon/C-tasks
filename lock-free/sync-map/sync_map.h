#pragma once

#include <atomic>
#include <unordered_map>
#include <memory>
#include <mutex>

#include "hazard_ptr.h"

template <class K, class V>
class SyncMap {
public:
    bool Lookup(const K& key, V* value) {
        Snapshot* snap = Acquire(&snapshot_);
        if (snap->dirty) {
            std::lock_guard<std::mutex> guard(lock_);
            ++operation_count_;
            if (operation_count_ > limit_) {
                snap->read_only = mutable_map_;
                snap->dirty = false;
                operation_count_ = 0;
            }
            if (!mutable_map_->contains(key)) {
                return false;
            }
            *value = (*mutable_map_)[key];
            return true;
        }

        if (!snap->read_only->contains(key)) {
            return false;
        }
        *value = (*snap->read_only)[key];
        return true;

        Release();
    }

    bool Insert(const K& key, const V& value) {
        Snapshot* snap = Acquire(&snapshot_);
        snap->dirty = true;
        operation_count_ = 0;
        Release();

        std::lock_guard<std::mutex> guard(lock_);
        if (mutable_map_->contains(key)) {
            return false;
        }
        (*mutable_map_)[key] = value;
        return true;
    }

    SyncMap() {
        mutable_map_ = std::make_shared<std::unordered_map<K, V>>();
        snapshot_ = new Snapshot();
        snapshot_.load()->read_only = std::make_shared<std::unordered_map<K, V>>();
    }

    ~SyncMap() {
        Retire(snapshot_.exchange(nullptr));
    }

private:
    struct Snapshot {
        std::shared_ptr<std::unordered_map<K, V>> read_only = nullptr;

        // Indicates that read_only snapshot may be incomplete and lookup should take lock.
        bool dirty = false;
    };

    std::atomic<Snapshot*> snapshot_ = nullptr;

    std::mutex lock_;
    std::shared_ptr<std::unordered_map<K, V>> mutable_map_ = nullptr;
    int operation_count_ = 0;
    const int limit_ = 5;
};
