#include <cstdio>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

// https://codeforces.com/blog/entry/160077
vector<int> first_reached(const vector<int>& a) {
    int n = a.size(), total = accumulate(a.begin(), a.end(), 0);
    vector<int> first(total + 1, n);
    first[0] = -1;
    first[a[0]] = 0;
    vector<int> delta{a[0]}, next;
    int prefix = a[0];
    for (int i = 1; i < n; ++i) {
        prefix += a[i];
        next.clear();
        int step = a[i - 1];
        // Each run of new sums with this step starts just above a
        // previous new sum, or at its complement in the current prefix.
        for (int p : delta) {
            for (int x : {p + step, prefix - p}) {
                while (x >= a[i] && x <= prefix && first[x] == n &&
                       first[x - a[i]] < i) {
                    first[x] = i;
                    next.push_back(x);
                    x += step;
                }
            }
        }
        delta.swap(next);
    }
    return first;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 1;
    vector<int> a(n);
    for (int& x : a) {
        if (scanf("%d", &x) != 1) return 1;
    }
    auto first = first_reached(a);
    string answer(first.size(), '0');
    for (size_t i = 0; i < first.size(); ++i)
        if (first[i] < n) answer[i] = '1';
    printf("%s\n", answer.c_str());
    return 0;
}
