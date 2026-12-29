#include "magic_squares.h"

#include <stdbool.h>

static bool is_magic(int m, int n, int grid[m][n], int r, int c) {
    int seen = 0, diagonal = 0, other = 0;
    for (int i = 0; i < 3; i++) {
        int row = 0, column = 0;
        for (int j = 0; j < 3; j++) {
            seen |= 1 << grid[r + i][c + j];
            row += grid[r + i][c + j];
            column += grid[r + j][c + i];
        }
        if (row != 15 || column != 15) return false;
        diagonal += grid[r + i][c + i];
        other += grid[r + i][c + 2 - i];
    }
    return seen == 0x3fe && diagonal == 15 && other == 15; /* the bits 1 to 9 */
}

int num_magic_squares_inside(int m, int n, int grid[m][n]) {
    int count = 0;
    for (int r = 0; r + 2 < m; r++) {
        for (int c = 0; c + 2 < n; c++) count += is_magic(m, n, grid, r, c);
    }
    return count;
}
