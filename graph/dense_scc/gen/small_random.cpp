#include <cstdlib>
#include "graph.h"
#include "random.h"

int main(int, char* argv[]) {
    int seed = std::atoi(argv[1]);
    Random gen(seed);
    const int sizes[] = {1, 2, 63, 64, 65};
    int n = sizes[seed];
    print_graph(n, [&](int, int) { return gen.uniform(0, n - 1) < 2; });
}
