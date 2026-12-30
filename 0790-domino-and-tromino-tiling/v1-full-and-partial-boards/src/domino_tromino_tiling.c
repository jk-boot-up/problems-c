#include "domino_tromino_tiling.h"

#include <stdlib.h>

#include "alloc.h"

#define MOD 1000000007

int num_tilings(int n) {
    /* full[i]: ways to cover i columns; part[i]: the same, but one cell of the next column is covered, too */
    long long *full = xcalloc((size_t)n + 1, sizeof *full), *part = xcalloc((size_t)n + 1, sizeof *part);
    full[0] = full[1] = part[1] = 1;
    for (int i = 2; i <= n; i++) {
        full[i] = (full[i - 1] + full[i - 2] + 2 * part[i - 2]) % MOD;
        part[i] = (full[i - 1] + part[i - 1]) % MOD;
    }
    int result = (int)full[n];
    free(full);
    free(part);
    return result;
}
