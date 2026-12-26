#include "../params.h"
#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int, char** argv) {
    int seed = std::atoi(argv[1]);
    std::vector<int> a;
    if (seed == 0) {
        // All subset sums are distinct and have no ternary digit 2.
        for (int x = 1; (3 * x - 1) / 2 <= T_MAX; x *= 3) a.push_back(x);
    } else if (seed == 1) {
        // The last item creates a single run of over four million
        // new sums with step 1, separated from the old sums by a gap.
        int sum = 0;
        for (int x = 1; 2 * (sum + x + 1) < T_MAX; x *= 2) {
            a.push_back(x);
            sum += x;
        }
        a.push_back(1);
        a.push_back(T_MAX - sum - 1);
    } else if (seed == 2) {
        // Overall gcd 1, but only residues 0 and 1 modulo 5 occur.
        for (int x = 5, left = T_MAX - 1; x <= left; x += 5) {
            a.push_back(x);
            left -= x;
        }
        a.push_back(1);
    } else {
        // N_MAX - 1 copies of 1; the last item leaves a single
        // missing sum between two otherwise dense intervals.
        a.assign(N_MAX - 1, 1);
        a.push_back(N_MAX + 1);
    }
    printf("%zu\n", a.size());
    for (size_t i = 0; i < a.size(); ++i)
        printf("%d%c", a[i], i + 1 == a.size() ? '\n' : ' ');
}
