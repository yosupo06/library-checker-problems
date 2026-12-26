#include <cstdio>
#include <cstdlib>

int main(int, char** argv) {
    int seed = std::atoi(argv[1]);
    // The last reachable bit lies immediately before, on, or after a
    // word boundary. Also exercise shifts by exactly 64 and 128.
    int word = 64 * (1 + seed / 3);
    printf("3\n%d 1 %d\n", word, word - 2 + seed % 3);
}
