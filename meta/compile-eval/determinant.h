#pragma once

#include <array>

template <unsigned long N>
constexpr void solve(const std::array<std::array<int, N>, N>& a, bool* used, unsigned long* seq,
                     unsigned long row, unsigned long& sum) {
    if (row == N) {
        int inv = 1;
        unsigned long tmp = 1;
        for (unsigned long i = 0; i < N; ++i) {
            tmp *= a[i][seq[i]];
            for (unsigned long j = i + 1; j < N; ++j) {
                if (seq[j] < seq[i]) {
                    inv *= -1;
                }
            }
        }
        sum += tmp * inv;
    }
    for (unsigned long i = 0; i < N; ++i) {
        if (!used[i]) {
            used[i] = true;
            seq[row] = i;
            solve(a, used, seq, row + 1, sum);
            used[i] = false;
        }
    }
}

template <unsigned long N>
constexpr unsigned long determinant(const std::array<std::array<int, N>, N>& a) {
    unsigned long ans = 0;
    bool used[N];
    unsigned long seq[N];
    for (unsigned long i = 0; i < N; ++i) {
        used[i] = false;
    }
    for (unsigned long i = 0; i < N; ++i) {
        seq[i] = 0;
    }
    solve<N>(a, used, seq, 0, ans);

    return ans;
}
