#include "rotting_oranges.h"

#include <stdbool.h>

static bool infect(int m, int n, int grid[m][n], int r, int c, int value) {
    if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != 1) return false;
    grid[r][c] = value;
    return true;
}

/* Oranges that rotted in the last minute hold the number `rotten`. */
static bool spread(int m, int n, int grid[m][n], int rotten) {
    bool changed = false;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != rotten) continue;
            changed |= infect(m, n, grid, r - 1, c, rotten + 1);
            changed |= infect(m, n, grid, r + 1, c, rotten + 1);
            changed |= infect(m, n, grid, r, c - 1, rotten + 1);
            changed |= infect(m, n, grid, r, c + 1, rotten + 1);
        }
    }
    return changed;
}

int oranges_rotting(int m, int n, int grid[m][n]) {
    int minutes = 0;
    while (spread(m, n, grid, minutes + 2)) minutes++;
    for (int i = 0; i < m * n; i++) {
        if (grid[i / n][i % n] == 1) return -1;
    }
    return minutes;
}
