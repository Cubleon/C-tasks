#pragma once

#include <type_traits>
#include <vector>

template <typename It, typename P, typename F>
void TransformIf(It begin, It end, P&& p, F&& f) {
    typedef std::remove_reference_t<decltype(*begin)> value_type;

    std::vector<std::pair<It, value_type>> logs;

    for (auto it = begin; it != end; ++it) {
        try {
            if (p(*it)) {
                try {
                    logs.emplace_back(it, *it);
                } catch (...) {
                }
                f(*it);
            }
        } catch (...) {
            for (std::pair<It, value_type>& el : logs) {
                try {
                    *el.first = el.second;
                } catch (...) {
                }
            }
            throw;
        }
    }
}