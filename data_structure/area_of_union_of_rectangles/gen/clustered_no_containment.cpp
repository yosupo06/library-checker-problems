#include <algorithm>
#include <utility>
#include <vector>
#include "random.h"
#include "../params.h"
using namespace std;

// No rectangle is contained in another: each has one side of length exactly W and a longer
// other side, the thin axis alternates, and thin sides on the same axis start at distinct
// coordinates. Positions are log-uniform, so endpoints cluster toward 0 at every scale and
// any fixed-width bucketing of coordinates puts many intervals in some bucket at once.
int main(int, char* argv[]) {

    long long seed = atoll(argv[1]);
    auto gen = Random(seed);

    int N = N_MAX;
    const int W = 200000;
    auto position = [&](int limit) {
        while (true) {
            int value = gen.uniform<int>(0, (1 << gen.uniform<int>(1, 30)) - 1);
            if (value <= limit) return value;
        }
    };
    vector<int> starts[2];
    for (int i = 0; i < N; i++) starts[i % 2].push_back(position(COORD_MAX - W));
    for (auto& s : starts) {
        sort(s.begin(), s.end());
        for (size_t i = 1; i < s.size(); i++) s[i] = max(s[i], s[i - 1] + 1);
        s.back() = min<int>(s.back(), COORD_MAX - W);
        for (size_t i = s.size() - 1; i > 0; i--) s[i - 1] = min(s[i - 1], s[i] - 1);
    }
    vector<pair<int, int>> thin;
    for (int axis = 0; axis < 2; axis++)
        for (int s : starts[axis]) thin.emplace_back(axis, s);
    gen.shuffle(thin.begin(), thin.end());

    printf("%d\n", N);
    for (auto [axis, s] : thin) {
        int length = gen.uniform<int>(W + 1, COORD_MAX - 1);
        int t = position(COORD_MAX - length);
        int L = s, R = s + W, D = t, U = t + length;
        if (axis) swap(L, D), swap(R, U);
        printf("%d %d %d %d\n", L, D, R, U);
    }
    return 0;
}
