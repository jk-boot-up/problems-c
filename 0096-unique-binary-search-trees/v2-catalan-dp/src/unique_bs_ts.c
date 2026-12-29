#include "unique_bs_ts.h"

#include <stdlib.h>

int num_trees(int n) {
    int *g = calloc((size_t)n + 1, sizeof *g);
    g[0] = 1;
    for (int k = 1; k <= n; k++) {
        for (int root = 1; root <= k; root++) g[k] += g[root - 1] * g[k - root];
    }
    int result = g[n];
    free(g);
    return result;
}
