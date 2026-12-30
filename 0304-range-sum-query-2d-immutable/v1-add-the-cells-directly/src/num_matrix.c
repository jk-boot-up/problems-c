#include "num_matrix.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

struct NumMatrix {
    int n;
    int *cells; /* row by row */
};

NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]) {
    NumMatrix *a = xmalloc(sizeof *a);
    *a = (NumMatrix){n, copy_ints(&matrix[0][0], m * n)};
    return a;
}

int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2) {
    int sum = 0;
    for (int r = row1; r <= row2; r++) {
        for (int c = col1; c <= col2; c++) sum += a->cells[r * a->n + c];
    }
    return sum;
}

void num_matrix_free(NumMatrix *a) {
    free(a->cells);
    free(a);
}
