#include <cstdio>
#include <cstdlib>

#include "../params.h"

// All coefficients of both inputs equal the same value v, whose 16-bit
// digits are all the same extreme value. The FFT error of all coefficient
// products then adds up in the same direction.
int main(int, char* argv[]) {
    int seed = atoi(argv[1]);
    const unsigned long long values[] = {
        0xFFFFFFFFFFFFFFFFULL,  // digits 65535: [0, 2^16) splits
        0x8000800080008000ULL,  // digits -32768 for centred splits
        0x7FFF7FFF7FFF7FFFULL,  // digits 32767 for centred splits
    };
    unsigned long long v = values[seed % 3];

    int n = N_AND_M_MAX;
    int m = N_AND_M_MAX;
    printf("%d %d\n", n, m);
    for (int i = 0; i < n; i++) {
        printf("%llu", v);
        if (i != n - 1) printf(" ");
    }
    printf("\n");
    for (int i = 0; i < m; i++) {
        printf("%llu", v);
        if (i != m - 1) printf(" ");
    }
    printf("\n");
    return 0;
}
