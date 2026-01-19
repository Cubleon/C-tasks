#pragma once

#include <memory>
#include <vector>
#include <string>
#include <unordered_map>

using std::string;

std::vector<std::unique_ptr<string>> Duplicate(const std::vector<std::shared_ptr<string>>& items) {
    std::vector<std::unique_ptr<string>> ret;

    for (const std::shared_ptr<string>& sptr : items) {
        ret.emplace_back(std::make_unique<string>(*sptr));
    }

    return ret;
}

std::vector<std::shared_ptr<string>> DeDuplicate(
    const std::vector<std::unique_ptr<string>>& items) {
    std::vector<std::shared_ptr<string>> ret;

    std::unordered_map<string, std::shared_ptr<string>> allocs;

    for (const std::unique_ptr<string>& uptr : items) {
        if (!allocs.contains(*uptr)) {
            allocs[*uptr] = std::make_shared<string>(*uptr);
        }
    }

    for (const std::unique_ptr<string>& uptr : items) {
        ret.emplace_back(allocs[*uptr]);
    }

    return ret;
}
