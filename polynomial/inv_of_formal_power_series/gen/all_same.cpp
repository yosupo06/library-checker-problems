#include <cstdio>
#include "random.h"
#include "../params.h"

// All coefficients equal v, so the answer is (1 - x) / v:
// two nonzero coefficients followed by N - 2 zeros.
int main(int, char* argv[]) {
    long long seed = atoll(argv[1]);
    auto gen = Random(seed);

    int n = N_MAX;
    int v = seed == 0 ? 1 : gen.uniform<int>(1, MOD - 1);

    printf("%d\n", n);
    for (int i = 0; i < n; i++) {
        printf("%d", v);
        if (i != n - 1) printf(" ");
    }
    printf("\n");
    return 0;
}
