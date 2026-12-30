#include "cherry_pickup_two.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns the most cherries from row r on with the robots in columns a and b; memo holds known results plus 1. */
static int collect(int m, int n, int grid[m][n], int memo[m][n][n], int r, int a, int b) {
    if (r == m) return 0;
    if (a < 0 || b < 0 || a == n || b == n) return -1; /* outside: worse than any valid way */
    if (memo[r][a][b] > 0) return memo[r][a][b] - 1;
    int below = 0;
    for (int p = a - 1; p <= a + 1; p++) {
        for (int q = b - 1; q <= b + 1; q++) below = imax(below, collect(m, n, grid, memo, r + 1, p, q));
    }
    int cherries = below + grid[r][a] + (a == b ? 0 : grid[r][b]);
    memo[r][a][b] = cherries + 1;
    return cherries;
}

int cherry_pickup(int m, int n, int grid[m][n]) {
    int (*memo)[n][n] = xcalloc((size_t)m, sizeof *memo);
    int result = collect(m, n, grid, memo, 0, 0, n - 1);
    free(memo);
    return result;
}
