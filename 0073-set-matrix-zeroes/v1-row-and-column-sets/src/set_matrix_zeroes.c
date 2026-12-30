#include "set_matrix_zeroes.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

void set_zeroes(int m, int n, int matrix[m][n]) {
    bool *zero_row = xcalloc((size_t)m, sizeof *zero_row), *zero_col = xcalloc((size_t)n, sizeof *zero_col);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 0) zero_row[i] = zero_col[j] = true;
        }
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (zero_row[i] || zero_col[j]) matrix[i][j] = 0;
        }
    }
    free(zero_row);
    free(zero_col);
}
