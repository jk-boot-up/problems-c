#include "transpose_matrix.h"

void transpose(int m, int n, int matrix[m][n], int out[n][m]) {
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) out[c][r] = matrix[r][c];
    }
}
