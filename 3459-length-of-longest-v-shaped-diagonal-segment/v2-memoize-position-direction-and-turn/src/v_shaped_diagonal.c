#include "v_shaped_diagonal.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static const int DR[] = {1, 1, -1, -1}, DC[] = {1, -1, -1, 1}; /* clockwise */

/* Returns the length of the longest rest from (r, c) on. The states 0 to 3 are directions before the turn, 4 to 7 after. */
static int go(int m, int n, int grid[m][n], int memo[m][n][8], int r, int c, int expected, int state) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != expected) return 0;
    if (memo[r][c][state] > 0) return memo[r][c][state];
    int d = state % 4, length = go(m, n, grid, memo, r + DR[d], c + DC[d], 2 - expected, state);
    if (state < 4) {
        int e = (d + 1) % 4;
        length = imax(length, go(m, n, grid, memo, r + DR[e], c + DC[e], 2 - expected, e + 4));
    }
    return memo[r][c][state] = 1 + length;
}

int len_of_v_diagonal(int m, int n, int grid[m][n]) {
    int (*memo)[n][8] = xcalloc((size_t)m, sizeof *memo), best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            for (int d = 0; d < 4 && grid[r][c] == 1; d++) {
                best = imax(best, 1 + go(m, n, grid, memo, r + DR[d], c + DC[d], 2, d));
            }
        }
    }
    free(memo);
    return best;
}
