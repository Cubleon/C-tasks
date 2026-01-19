#pragma once

#include <constexpr_map.h>

#include <cstddef>
#include <type_traits>
#include <utility>

template <class K, class V, int S>
constexpr auto Sort(ConstexprMap<K, V, S> map) {
    ConstexprMap<K, V, S> sorted;
    if constexpr (std::is_integral_v<K>) {
        for (size_t i = 0; i < S; ++i) {
            size_t ind = 0;
            for (size_t j = 1; j < map.Size(); ++j) {
                if (map.GetByIndex(j).first > map.GetByIndex(0).first) {
                    ind = j;
                }
            }
            sorted[map.GetByIndex(ind).first] = map.GetByIndex(ind).second;
            map.Erase(map.GetByIndex(ind).first);
        }

    } else {
        for (size_t i = 0; i < S; ++i) {
            size_t ind = 0;
            for (size_t j = 1; j < map.Size(); ++j) {
                if (map.GetByIndex(j).first < map.GetByIndex(0).first) {
                    ind = j;
                }
            }
            sorted[map.GetByIndex(ind).first] = map.GetByIndex(ind).second;
            map.Erase(map.GetByIndex(ind).first);
        }
    }
    return sorted;
}
