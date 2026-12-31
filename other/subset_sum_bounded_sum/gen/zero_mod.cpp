#include <cstdio>
#include <cstdlib>
#include <vector>

int main(int, char** argv) {
    int seed = std::atoi(argv[1]);
    long long mod = seed == 0 ? 998244353 : 1000000007;
    // Make the number of subsets summing to 3 exactly mod:
    // C(ones, 3) + ones * twos + threes.
    auto choose3 = [](long long n) { return n * (n - 1) * (n - 2) / 6; };
    int ones = 3;
    while (choose3(ones + 1) <= mod) ++ones;
    int rem = mod - choose3(ones);
    std::vector<int> a(ones, 1);
    a.insert(a.end(), rem / ones, 2);
    a.insert(a.end(), rem % ones, 3);
    printf("%zu\n", a.size());
    for (size_t i = 0; i < a.size(); ++i)
        printf("%d%c", a[i], i + 1 == a.size() ? '\n' : ' ');
}
