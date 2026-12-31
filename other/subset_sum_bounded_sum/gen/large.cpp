#include "random.h"
#include "../params.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int, char** argv) {
    int seed = std::atoi(argv[1]);
    Random rng(seed);
    std::vector<int> a;
    int left = T_MAX;
    auto add = [&](int x) {
        a.push_back(x);
        left -= x;
    };
    if (seed == 0) {
        add(left);
    } else if (seed == 1) {
        a.assign(N_MAX, T_MAX / N_MAX);
    } else if (seed == 2) {
        // A long dense interval followed by a disjoint copy.
        while (left > T_MAX / 2 + 50 && a.size() + 1 < N_MAX) add(rng.uniform(1, 50));
        add(left);
    } else if (seed == 3) {
        while (left > 10000) add(rng.uniform(3000, 10000));
        add(left);
    } else {
        int scale = seed == 6 ? 2 : 1;
        for (int x = scale; x <= left; x += scale) add(x);
        if (left) add(left);
        if (seed == 4) std::reverse(a.begin(), a.end());
        else rng.shuffle(a.begin(), a.end());
    }
    printf("%zu\n", a.size());
    for (size_t i = 0; i < a.size(); ++i)
        printf("%d%c", a[i], i + 1 == a.size() ? '\n' : ' ');
}
