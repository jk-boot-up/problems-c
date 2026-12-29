#include "shift2_d_grid.h"

#include "util.h"

void shift_grid(int m, int n, int grid[m][n], int k) {
    for (; k > 0; k--) {
        int carried = grid[m - 1][n - 1];
        for (int r = 0; r < m; r++) {
            for (int c = 0; c < n; c++) swap_int(&grid[r][c], &carried);
        }
    }
}
