#include "equal_row_column_pairs.h"

int equal_pairs(int n, int grid[n][n]) {
    int pairs = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int i = 0;
            while (i < n && grid[r][i] == grid[i][c]) i++;
            if (i == n) pairs++;
        }
    }
    return pairs;
}
