#include "unique_paths_three.h"

/* left: number of cells that still have to be visited after this one */
static int walk(int m, int n, int grid[m][n], int r, int c, int left) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] < 0) return 0;
    if (grid[r][c] == 2) return left == 0;
    int before = grid[r][c];
    grid[r][c] = -1;
    int paths = walk(m, n, grid, r + 1, c, left - 1) + walk(m, n, grid, r - 1, c, left - 1)
              + walk(m, n, grid, r, c + 1, left - 1) + walk(m, n, grid, r, c - 1, left - 1);
    grid[r][c] = before;
    return paths;
}

int unique_paths_iii(int m, int n, int grid[m][n]) {
    int left = 0, start = 0;
    for (int i = 0; i < m * n; i++) {
        left += grid[i / n][i % n] >= 0;
        if (grid[i / n][i % n] == 1) start = i;
    }
    return walk(m, n, grid, start / n, start % n, left - 1);
}
