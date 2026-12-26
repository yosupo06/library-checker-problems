#include "testlib.h"
#include "params.h"

int main() {
    registerValidation();
    int n = inf.readInt(1, N_MAX);
    inf.readChar('\n');
    int remaining = T_MAX;
    for (int i = 0; i < n; ++i) {
        if (i) inf.readSpace();
        remaining -= inf.readInt(1, remaining - (n - i - 1));
    }
    inf.readChar('\n');
    inf.readEof();
}
