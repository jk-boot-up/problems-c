#include "island_perimeter.h"

int island_perimeter(int m, int n, int grid[m][n]) {
    int land = 0, shared = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != 1) continue;
            land++;
            if (r > 0 && grid[r - 1][c] == 1) shared++;
            if (c > 0 && grid[r][c - 1] == 1) shared++;
        }
    }
    return 4 * land - 2 * shared;
}
