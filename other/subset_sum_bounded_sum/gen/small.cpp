#include "random.h"
#include <cstdio>
#include <cstdlib>

int main(int, char** argv) {
    int seed = std::atoi(argv[1]);
    Random rng(seed);
    int n = 2 + seed * seed;
    printf("%d\n", n);
    for (int i = 0; i < n; ++i)
        printf("%d%c", rng.uniform(1, 3 + seed * 10), i + 1 == n ? '\n' : ' ');
}
