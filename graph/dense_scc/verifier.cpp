#include <string>
#include "testlib.h"
#include "params.h"

int main() {
    registerValidation();
    int n = inf.readInt(1, N_MAX, "N");
    inf.readChar('\n');
    int width = (n + 3) / 4;
    pattern hex_row("[0-9A-F]{" + std::to_string(width) + "}");
    for (int i = 0; i < n; ++i) {
        std::string row = inf.readToken(hex_row, "S");
        if (n % 4) {
            ensuref(row.back() < '0' + (1 << (n % 4)),
                    "Nonzero padding bits in row %d", i);
        }
        inf.readChar('\n');
    }
    inf.readEof();
}
