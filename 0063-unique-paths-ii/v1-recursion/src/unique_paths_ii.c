#include "unique_paths_ii.h"

static int ways(int m, int n, int grid[m][n], int r, int c) {
    if (r < 0 || c < 0 || grid[r][c] == 1) return 0;
    if (r == 0 && c == 0) return 1;
    return ways(m, n, grid, r - 1, c) + ways(m, n, grid, r, c - 1);
}

int unique_paths_with_obstacles(int m, int n, int grid[m][n]) {
    return ways(m, n, grid, m - 1, n - 1);
}
