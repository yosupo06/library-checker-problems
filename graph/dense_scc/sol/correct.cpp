#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <utility>
#include <vector>

using namespace std;
using Graph = vector<vector<uint64_t>>;

// Append vertices in finishing order. On return from a child, intersect
// the current word with unseen again, since the child may have visited it.
void dfs(const Graph& g, int root, vector<uint64_t>& unseen, vector<int>& order) {
    if (!(unseen[root / 64] >> (root % 64) & 1)) return;
    vector<pair<int, int>> stack;
    auto push = [&](int v) {
        unseen[v / 64] &= ~(uint64_t(1) << (v % 64));
        stack.emplace_back(v, 0);
    };
    push(root);
    while (!stack.empty()) {
        int v = stack.back().first;
        int& i = stack.back().second;
        while (i < int(unseen.size()) && !(g[v][i] & unseen[i])) ++i;
        if (i == int(unseen.size())) {
            order.push_back(v);
            stack.pop_back();
        } else {
            push(64 * i + __builtin_ctzll(g[v][i] & unseen[i]));
        }
    }
}

int main() {
    int n;
    scanf("%d", &n);
    int words = (n + 63) / 64;
    Graph g(n, vector<uint64_t>(words)), rev(n, vector<uint64_t>(words));
    vector<char> row((n + 3) / 4 + 1);
    for (int i = 0; i < n; ++i) {
        scanf("%s", row.data());
        for (int j = 0; j < n; j += 4) {
            char c = row[j / 4];
            unsigned x = c <= '9' ? c - '0' : c - 'A' + 10;
            g[i][j / 64] |= uint64_t(x) << (j % 64);
            while (x) {
                int v = j + __builtin_ctz(x);
                rev[v][i / 64] |= uint64_t(1) << (i % 64);
                x &= x - 1;
            }
        }
    }

    vector<int> order;
    vector<uint64_t> unseen(words, ~uint64_t(0));
    for (int v = 0; v < n; ++v) dfs(g, v, unseen, order);

    reverse(order.begin(), order.end());
    fill(unseen.begin(), unseen.end(), ~uint64_t(0));
    vector<vector<int>> groups;
    for (int v : order) {
        vector<int> group;
        dfs(rev, v, unseen, group);
        if (!group.empty()) groups.push_back(std::move(group));
    }
    printf("%d\n", int(groups.size()));
    for (const auto& group : groups) {
        printf("%d", int(group.size()));
        for (int v : group) printf(" %d", v);
        printf("\n");
    }
}
