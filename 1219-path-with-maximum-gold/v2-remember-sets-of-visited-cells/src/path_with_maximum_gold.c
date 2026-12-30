#include "path_with_maximum_gold.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

/* Most gold from this cell on; bit i of used belongs to the gold cell with number i. */
static int collect(int m, int n, int grid[m][n], int number[m][n], int r, int c, int used, HashMap *memo) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] == 0) return 0;
    int bit = 1 << number[r][c];
    if (used & bit) return 0;
    long long key = 32LL * used + number[r][c];
    const long long *known = map_find(memo, key);
    if (known) return (int)*known;
    used |= bit;
    int down = collect(m, n, grid, number, r + 1, c, used, memo), up = collect(m, n, grid, number, r - 1, c, used, memo);
    int right = collect(m, n, grid, number, r, c + 1, used, memo), left = collect(m, n, grid, number, r, c - 1, used, memo);
    int gold = grid[r][c] + imax(imax(down, up), imax(right, left));
    map_put(memo, key, gold);
    return gold;
}

int get_maximum_gold(int m, int n, int grid[m][n]) {
    int (*number)[n] = xcalloc((size_t)m, sizeof *number), count = 0, best = 0;
    HashMap memo = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] > 0) number[r][c] = count++;
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, collect(m, n, grid, number, r, c, 0, &memo));
    }
    free(number);
    map_free(&memo);
    return best;
}
