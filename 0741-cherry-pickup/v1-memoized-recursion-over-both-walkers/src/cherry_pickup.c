#include "cherry_pickup.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

enum { NONE = -1000000 };

/* Returns the most cherries both walkers can still collect; the cache holds INT_MIN if this is unknown. */
static int collect(int n, int grid[n][n], int cache[n][n][n], int r1, int c1, int r2) {
    int c2 = r1 + c1 - r2;
    if (r1 == n || c1 == n || r2 == n || c2 == n || grid[r1][c1] < 0 || grid[r2][c2] < 0) return NONE;
    if (r1 == n - 1 && c1 == n - 1) return grid[r1][c1];
    int *known = &cache[r1][c1][r2];
    if (*known != INT_MIN) return *known;
    int down = imax(collect(n, grid, cache, r1 + 1, c1, r2 + 1), collect(n, grid, cache, r1 + 1, c1, r2));
    int right = imax(collect(n, grid, cache, r1, c1 + 1, r2 + 1), collect(n, grid, cache, r1, c1 + 1, r2));
    return *known = imax(down, right) + grid[r1][c1] + (r1 == r2 ? 0 : grid[r2][c2]);
}

int cherry_pickup(int n, int grid[n][n]) {
    int (*cache)[n][n] = xmalloc((size_t)n * sizeof *cache);
    for (int i = 0; i < n * n * n; i++) cache[i / n / n][i / n % n][i % n] = INT_MIN;
    int cherries = collect(n, grid, cache, 0, 0, 0);
    free(cache);
    return imax(0, cherries);
}
