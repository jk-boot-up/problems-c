#include "number_of_closed_islands.h"

#include <stdbool.h>

/* Visits the island at this cell and returns false if the way leads out of the grid. */
static bool enclosed(int m, int n, int grid[m][n], int r, int c) {
    if (r < 0 || c < 0 || r == m || c == n) return false;
    if (grid[r][c] != 0) return true;
    grid[r][c] = 2; /* visited */
    bool down = enclosed(m, n, grid, r + 1, c), up = enclosed(m, n, grid, r - 1, c); /* always visit all sides */
    bool right = enclosed(m, n, grid, r, c + 1), left = enclosed(m, n, grid, r, c - 1);
    return down && up && right && left;
}

int closed_island(int m, int n, int grid[m][n]) {
    int closed = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) closed += grid[r][c] == 0 && enclosed(m, n, grid, r, c);
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) grid[r][c] %= 2; /* visited land becomes 0 again */
    }
    return closed;
}
