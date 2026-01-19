template <bool B, const unsigned long long L1, const unsigned long long R1, const unsigned long long L2, const unsigned long long R2>
struct Conditional {};

template <const unsigned long long L1, const unsigned long long R1, const unsigned long long L2, const unsigned long long R2>
struct Conditional<true, L1, R1, L2, R2> {
    static const unsigned long long l = L1;
    static const unsigned long long r = R1;
};

template <const unsigned long long L1, const unsigned long long R1, const unsigned long long L2, const unsigned long long R2>
struct Conditional<false, L1, R1, L2, R2> {
    static const unsigned long long l = L2;
    static const unsigned long long r = R2;
};

template <unsigned long long L, unsigned long long R, unsigned long long N, unsigned long long diff = R - L>
struct BinarySearch {
    static const unsigned long long value =
        BinarySearch<Conditional<(R + L) / 2 * (R + L) / 2 >= N, L, (R + L) / 2, (L + R) / 2, R>::l,
                     Conditional<(R + L) / 2 * (R + L) / 2 >= N, L, (R + L) / 2, (L + R) / 2, R>::r,
                     N>::value;
};

template <const unsigned long long L, const unsigned long long R, const unsigned long long N>
struct BinarySearch<L, R, N, 1> {
    static const unsigned long long value = R;
};

template <const unsigned long long N>
struct Sqrt {
    static const unsigned long long value = BinarySearch<1, N, N>::value;
};

template <>
struct Sqrt<1> {
    static const unsigned long long value = 1;
};
