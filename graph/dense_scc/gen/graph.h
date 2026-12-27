#pragma once
#include <cstdio>
#include <string>

template <class F>
void print_graph(int n, F edge) {
    std::printf("%d\n", n);
    std::string row((n + 3) / 4, '0');
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; j += 4) {
            int x = 0;
            for (int k = 0; k < 4 && j + k < n; ++k) {
                if (edge(i, j + k)) x |= 1 << k;
            }
            row[j / 4] = "0123456789ABCDEF"[x];
        }
        std::puts(row.c_str());
    }
}
