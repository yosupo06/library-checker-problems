#include <cstdlib>
#include "graph.h"
#include "random.h"
#include "../params.h"

int main(int, char* argv[]) {
    int seed = std::atoi(argv[1]);
    int n = N_MAX - 3 + seed;
    Random gen(seed);
    auto p = gen.perm<int>(n);
    print_graph(n, [&](int i, int j) {
        if (seed == 0) return false;
        if (seed == 1) return (i + 1) % n == j;
        if (seed == 2) return p[i] < p[j];
        return true;
    });
}
