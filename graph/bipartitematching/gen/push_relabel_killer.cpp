#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>

#include "random.h"

int main(int, char* argv[]) {
    // Two high-degree right vertices and a third right vertex share two left
    // neighbors. Repeatedly reassigning those neighbors can make a relabeling
    // algorithm scan the same large adjacency lists many times.
    constexpr int side = 100000;
    constexpr int bank = 66640;
    constexpr int path_length = 3;

    const int anchor_right = 3 + bank;
    const int path_left = bank + 2;
    const int path_right = anchor_right + 1;
    const int decoy_left = path_left + path_length;
    const int decoy_right = path_right + path_length;
    std::vector<std::pair<int, int>> edges;
    auto add = [&](int l, int r) { edges.emplace_back(l, r); };

    // Short augmenting paths can be used up before the path to the hubs.
    auto add_decoys = [&] {
        add(decoy_left, decoy_right);
        for (int i = 0; i < 2; ++i) {
            const int x = decoy_left + 1 + i;
            const int y = decoy_left + 3 + i;
            const int root = decoy_left + 5 + i;
            const int a = decoy_right + 1 + i;
            const int q = decoy_right + 3 + i;
            const int z = decoy_right + 5 + i;
            add(decoy_left, q);
            add(x, a);
            add(x, q);
            add(y, q);
            add(y, z);
            add(root, a);
            add(root, decoy_right);
            add(root, path_right);
        }
        add(decoy_left + 7, path_right);
    };
    auto add_slots = [&] {
        add(bank + 1, 0);
        add(bank, 0);
        add(bank, 1);
        add(bank, 2);
        add(bank + 1, 1);
        add(bank + 1, 2);
    };

    // Each of the other neighbors of the two large hubs has a private right
    // neighbor, so a large adjacency list need not offer a free vertex.
    for (int i = 0; i < bank; ++i) add(i, 3 + i);
    add_decoys();
    for (int i = 0; i < path_length; ++i) {
        add(path_left + i, path_right + i);
        add(path_left + i, i + 1 == path_length ? anchor_right : path_right + i + 1);
    }
    add(bank, anchor_right);
    add_slots();

    // Use the tested seed 1 for the first case (index 0).
    const auto seed = std::strtoull(argv[1], nullptr, 10) + 1;
    Random rng(seed);
    std::vector<int> left_id(side);
    const int width = side - (decoy_left + 8 - bank);
    std::vector<int> pool(width);
    std::iota(pool.begin(), pool.end(), 0);
    for (int i = 0; i < bank; ++i) {
        const int j = rng.uniform(0, width - i - 1);
        left_id[i] = pool[j];
        pool[j] = pool[width - i - 1];
    }
    std::sort(left_id.begin(), left_id.begin() + bank);
    std::iota(left_id.begin() + bank, left_id.end(), width);

    for (int hub = 0; hub < 2; ++hub) {
        std::vector<std::tuple<int, std::uint64_t, int>> priority;
        for (int i = 0; i < bank; ++i) {
            const auto key = rng.uniform<std::uint64_t>(0, std::numeric_limits<std::uint64_t>::max());
            priority.emplace_back(left_id[i] % 64, key, i);
        }
        std::sort(priority.begin(), priority.end());
        for (const auto& item : priority) add(std::get<2>(item), hub);
    }

    std::printf("%d %d %zu\n", side, side, edges.size());
    for (auto [l, r] : edges) {
        std::printf("%d %d\n", left_id[l], r);
    }
}
