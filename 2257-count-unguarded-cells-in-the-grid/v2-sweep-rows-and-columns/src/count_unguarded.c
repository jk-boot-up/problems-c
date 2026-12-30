#include "count_unguarded.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

enum { EMPTY, SEEN, GUARD, WALL };

/* Goes from (r, c) to the other end of the grid and marks what a guard in this line sees. */
static void sweep(int m, int n, char grid[m][n], int r, int c, int dr, int dc) {
    bool seen = false;
    for (; r >= 0 && c >= 0 && r < m && c < n; r += dr, c += dc) {
        if (grid[r][c] >= GUARD) seen = grid[r][c] == GUARD;
        else if (seen) grid[r][c] = SEEN;
    }
}

int count_unguarded(int m, int n, int (*guards)[2], int guard_count, int (*walls)[2], int wall_count) {
    char (*grid)[n] = xcalloc((size_t)m, sizeof *grid);
    for (int i = 0; i < guard_count; i++) grid[guards[i][0]][guards[i][1]] = GUARD;
    for (int i = 0; i < wall_count; i++) grid[walls[i][0]][walls[i][1]] = WALL;
    for (int r = 0; r < m; r++) {
        sweep(m, n, grid, r, 0, 0, 1);
        sweep(m, n, grid, r, n - 1, 0, -1);
    }
    for (int c = 0; c < n; c++) {
        sweep(m, n, grid, 0, c, 1, 0);
        sweep(m, n, grid, m - 1, c, -1, 0);
    }
    int unseen = 0;
    for (int i = 0; i < m * n; i++) unseen += grid[i / n][i % n] == EMPTY;
    free(grid);
    return unseen;
}
