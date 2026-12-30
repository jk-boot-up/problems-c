#include "domino_tromino_tiling.h"

#include <stdlib.h>

#include "alloc.h"

#define MOD 1000000007

int num_tilings(int n) {
    long long *f = xcalloc((size_t)n + 3, sizeof *f);
    f[0] = f[1] = 1;
    f[2] = 2;
    for (int i = 3; i <= n; i++) f[i] = (2 * f[i - 1] + f[i - 3]) % MOD;
    int result = (int)f[n];
    free(f);
    return result;
}
