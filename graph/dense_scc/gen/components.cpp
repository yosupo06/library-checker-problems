#include <algorithm>
#include <cstdlib>
#include <vector>
#include "graph.h"
#include "random.h"
#include "../params.h"

int main(int, char* argv[]) {
    int seed = std::atoi(argv[1]);
    Random gen(seed);
    int n = N_MAX - seed;
    auto p = gen.perm<int>(n);
    if (seed == 0) {
        // Two cliques joined by a single edge.
        print_graph(n, [&](int i, int j) {
            return (p[i] < n / 2) == (p[j] < n / 2) ||
                   (p[i] == n / 2 - 1 && p[j] == n / 2);
        });
        return 0;
    }

    // Plant a cycle in each block, then add edges within and between
    // blocks without creating a cycle between distinct blocks.
    std::vector<int> block(n), next(n);
    for (int l = 0; l < n;) {
        int r = std::min(n, l + gen.uniform(1, 100));
        for (int i = l; i < r; ++i) {
            block[p[i]] = l;
            next[p[i]] = p[i + 1 == r ? l : i + 1];
        }
        l = r;
    }
    print_graph(n, [&](int i, int j) {
        return next[i] == j || (block[i] <= block[j] && gen.uniform_bool());
    });
}
