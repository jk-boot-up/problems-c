#include "reshape_matrix.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool matrix_reshape(int m, int n, int mat[m][n], int r, int c, int out[r][c]) {
    if (m * n != r * c) return false;
    size_t row = (size_t)n * sizeof(int), out_row = (size_t)c * sizeof(int);
    int *flat = xmalloc((size_t)m * row);
    for (int i = 0; i < m; i++) memcpy(flat + i * n, mat[i], row);
    for (int i = 0; i < r; i++) memcpy(out[i], flat + i * c, out_row);
    free(flat);
    return true;
}
