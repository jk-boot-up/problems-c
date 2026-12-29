#include "island_perimeter.h"

#include <stdbool.h>

static bool water(int m, int n, int grid[m][n], int r, int c) {
    return r < 0 || c < 0 || r == m || c == n || grid[r][c] == 0;
}

int island_perimeter(int m, int n, int grid[m][n]) {
    int perimeter = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 0) continue;
            perimeter += water(m, n, grid, r - 1, c) + water(m, n, grid, r + 1, c);
            perimeter += water(m, n, grid, r, c - 1) + water(m, n, grid, r, c + 1);
        }
    }
    return perimeter;
}
