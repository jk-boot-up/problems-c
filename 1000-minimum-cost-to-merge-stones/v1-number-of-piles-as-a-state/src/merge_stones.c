#include "merge_stones.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

enum { NONE = 1000000 };

/* Returns the lowest cost to turn the piles i to j into m piles, or NONE; memo holds known results, otherwise -1. */
static int piles(const int *prefix, int n, int k, int memo[n][n][k + 1], int i, int j, int m) {
    if (i == j) return m == 1 ? 0 : NONE;
    if (m > j - i + 1) return NONE;
    if (memo[i][j][m] >= 0) return memo[i][j][m];
    int best = NONE;
    if (m == 1) best = imin(NONE, piles(prefix, n, k, memo, i, j, k) + prefix[j + 1] - prefix[i]);
    for (int mid = i; m > 1 && mid < j; mid += k - 1) {
        best = imin(best, piles(prefix, n, k, memo, i, mid, 1) + piles(prefix, n, k, memo, mid + 1, j, m - 1));
    }
    return memo[i][j][m] = best;
}

int merge_stones(const int *stones, int n, int k) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix), (*memo)[n][k + 1] = xmalloc((size_t)n * sizeof *memo);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + stones[i];
    memset(memo, -1, (size_t)n * sizeof *memo);
    int cost = piles(prefix, n, k, memo, 0, n - 1, 1);
    free(prefix);
    free(memo);
    return cost >= NONE ? -1 : cost;
}
