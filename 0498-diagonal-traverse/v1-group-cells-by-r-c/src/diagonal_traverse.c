#include "diagonal_traverse.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

void find_diagonal_order(int m, int n, int mat[m][n], int *out) {
    Vec *diagonals = xcalloc((size_t)(m + n - 1), sizeof *diagonals);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) vec_push(&diagonals[r + c], mat[r][c]);
    }
    for (int d = 0; d < m + n - 1; d++) {
        int size = diagonals[d].len;
        for (int i = 0; i < size; i++) *out++ = diagonals[d].data[d % 2 == 0 ? size - 1 - i : i];
        vec_free(&diagonals[d]);
    }
    free(diagonals);
}
