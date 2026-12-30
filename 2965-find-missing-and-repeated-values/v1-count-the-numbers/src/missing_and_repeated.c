#include "missing_and_repeated.h"

#include <stdlib.h>

#include "alloc.h"

void find_missing_and_repeated_values(int n, int grid[n][n], int out[2]) {
    int *count = xcalloc((size_t)(n * n) + 1, sizeof *count);
    for (int i = 0; i < n * n; i++) count[grid[i / n][i % n]]++;
    for (int x = 1; x <= n * n; x++) {
        if (count[x] == 2) out[0] = x;
        if (count[x] == 0) out[1] = x;
    }
    free(count);
}
