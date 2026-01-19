#pragma once

constexpr int next_prime(int x) {
    if (x == 1) {
        return 2;
    }
    while (true) {
        bool flag = false;
        for (int i = 2; i * i <= x; ++i) {
            if (x % i == 0) {
                flag = true;
                break;
            }
        }
        if (!flag) {
            return x;
        }
        ++x;
    }
}
