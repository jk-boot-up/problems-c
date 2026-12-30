#include "unique_bs_ts.h"

#include <stdlib.h>

#include "alloc.h"

int num_trees(int n) {
    int *g = xcalloc((size_t)n + 1, sizeof *g);
    g[0] = 1;
    for (int k = 1; k <= n; k++) {
        for (int root = 1; root <= k; root++) g[k] += g[root - 1] * g[k - root];
    }
    int result = g[n];
    free(g);
    return result;
}
