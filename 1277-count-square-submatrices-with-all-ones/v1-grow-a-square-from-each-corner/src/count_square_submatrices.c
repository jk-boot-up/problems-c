#include "count_square_submatrices.h"

#include <stdbool.h>

/* Returns whether the square of side k + 1 at (r, c) fits and its last row and column contain only ones. */
static bool border(int m, int n, int matrix[m][n], int r, int c, int k) {
    if (r + k >= m || c + k >= n) return false;
    for (int i = 0; i <= k; i++) {
        if (matrix[r + k][c + i] == 0 || matrix[r + i][c + k] == 0) return false;
    }
    return true;
}

int count_squares(int m, int n, int matrix[m][n]) {
    int total = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            for (int k = 0; border(m, n, matrix, r, c, k); k++) total++;
        }
    }
    return total;
}
