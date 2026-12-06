#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <utility>
#include <vector>

#include "random.h"

int main(int, char* argv[]) {
    constexpr int side = 100000;
    constexpr int bits = 7;
    constexpr int width = 1 << bits;
    constexpr int layers = (bits + 2) * width;

    std::vector<std::pair<int, int>> layered;
    for (int layer = 0; layer <= bits; ++layer) {
        for (int j = 0; j < width; ++j) {
            const int v = layer * width + j;
            layered.emplace_back(v, v);
        }
    }
    for (int layer = 0; layer < bits; ++layer) {
        for (int j = 0; j < width; ++j) {
            layered.emplace_back((layer + 1) * width + j, layer * width + j);
            layered.emplace_back((layer + 1) * width + (j ^ (1 << layer)),
                                 layer * width + j);
        }
    }
    for (int j = 0; j < width; ++j) {
        layered.emplace_back((bits + 1) * width + j, bits * width + j);
        layered.emplace_back(j, (bits + 1) * width + j);
    }

    // A right hub and its transposed left hub have separate private banks.
    // The layered ends keep augmenting paths after short warm-up passes, while
    // each hub retains a large adjacency list.
    const int bank = (200000 - 2 * static_cast<int>(layered.size()) - 2 * width) / 4;
    const int hub = layers + bank;
    const int offset = hub + 1;
    std::vector<std::pair<int, int>> edges;
    edges.reserve(200000);
    edges.insert(edges.end(), layered.begin(), layered.end());
    for (int i = 0; i < bank; ++i) {
        edges.emplace_back(layers + i, layers + i);
        edges.emplace_back(layers + i, hub);
    }
    for (int j = 0; j < width; ++j) edges.emplace_back(j, hub);

    for (auto [l, r] : layered) edges.emplace_back(offset + r, offset + l);
    for (int i = 0; i < bank; ++i) {
        edges.emplace_back(offset + layers + i, offset + layers + i);
        edges.emplace_back(offset + hub, offset + layers + i);
    }
    for (int j = 0; j < width; ++j) edges.emplace_back(offset + hub, offset + j);

    // Move the right blocks across so transposing the input preserves the
    // entire edge set, including vertex numbers.
    const int period = 2 * offset;
    for (auto& edge : edges) edge.second = (edge.second + offset) % period;

    Random rng(std::strtoull(argv[1], nullptr, 10));
    rng.shuffle(edges.begin(), edges.end());
    std::printf("%d %d %zu\n", side, side, edges.size());
    for (auto [l, r] : edges) std::printf("%d %d\n", l, r);
}
