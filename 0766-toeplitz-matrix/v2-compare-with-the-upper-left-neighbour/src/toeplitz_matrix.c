#include "toeplitz_matrix.h"

#include <stdbool.h>

bool is_toeplitz_matrix(int m, int n, int matrix[m][n]) {
    for (int r = 1; r < m; r++) {
        for (int c = 1; c < n; c++) {
            if (matrix[r][c] != matrix[r - 1][c - 1]) return false;
        }
    }
    return true;
}
