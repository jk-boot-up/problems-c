#include "reshape_matrix.h"

#include <stdbool.h>

bool matrix_reshape(int m, int n, int mat[m][n], int r, int c, int out[r][c]) {
    if (m * n != r * c) return false;
    for (int k = 0; k < m * n; k++) out[k / c][k % c] = mat[k / n][k % n];
    return true;
}
