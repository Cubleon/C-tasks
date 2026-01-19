#pragma once

#include <cstdint>

constexpr int hash(const char *s, uint64_t p, uint64_t mod) {
    return *s == '\0' ? 0 : ((*s) + hash(s + 1, p, mod) * p) % mod;
}
