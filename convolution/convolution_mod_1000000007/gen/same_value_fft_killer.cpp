#include <cstdio>
#include <cstdlib>

#include "../params.h"

// All coefficients of both inputs equal the same value v.
// Every digit of the split is then constant, so the FFT error of all
// coefficient products adds up in the same direction.
long long value(int seed) {
    const long long half = MOD / 2;
    const long long B = 1 << 15;
    switch (seed) {
        case 0:
            // largest value: hits [0, B) digit splits
            return MOD - 1;
        case 1:
            // top digit at its maximum, low digit 0, for base 32000
            return MOD / 32000 * 32000;
        case 2: {
            // both centred base-2^15 digits near their extremes after
            // moving v to [-MOD/2, MOD/2]: v = h * B - B/2, v <= MOD/2
            long long h = (half + B / 2) / B;
            return h * B - B / 2;
        }
        default:
            // negative counterpart of case 2
            return MOD - value(2);
    }
}

int main(int, char* argv[]) {
    int seed = atoi(argv[1]);
    long long v = value(seed);

    int n = N_AND_M_MAX;
    int m = N_AND_M_MAX;
    printf("%d %d\n", n, m);
    for (int i = 0; i < n; i++) {
        printf("%lld", v);
        if (i != n - 1) printf(" ");
    }
    printf("\n");
    for (int i = 0; i < m; i++) {
        printf("%lld", v);
        if (i != m - 1) printf(" ");
    }
    printf("\n");
    return 0;
}
