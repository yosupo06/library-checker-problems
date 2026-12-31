#include <string>
#include <vector>
#include "testlib.h"

int main(int argc, char* argv[]) {
    registerTestlibCmd(argc, argv);
    int n = inf.readInt();
    int k = ouf.readInt(1, n);
    std::vector<int> pos(n, -1);
    for (int i = 0; i < k; ++i) {
        int size = ouf.readInt(1, n);
        for (int j = 0; j < size; ++j) {
            int v = ouf.readInt(0, n - 1);
            if (pos[v] != -1) quitf(_wa, "Vertex %d appears twice", v);
            pos[v] = i;
        }
    }
    for (int v = 0; v < n; ++v) {
        if (pos[v] == -1) quitf(_wa, "Missing vertex %d", v);
    }

    // Group indices cannot decrease along a path, so no SCC can be split.
    // Matching the number of SCCs then rules out merging any of them.
    for (int v = 0; v < n; ++v) {
        std::string row = inf.readToken();
        for (int j = 0; j < n; ++j) {
            if (pos[v] <= pos[j]) continue;
            char c = row[j / 4];
            int digit = c <= '9' ? c - '0' : c - 'A' + 10;
            if (digit & (1 << (j % 4))) {
                quitf(_wa, "Edge %d -> %d goes backwards", v, j);
            }
        }
    }
    int expected = ans.readInt(1, n);
    if (k < expected) quitf(_wa, "Expected %d components, found %d", expected, k);
    if (k > expected) quitf(_fail, "Valid partition into more groups than the jury answer");
    quitf(_ok, "OK");
}
