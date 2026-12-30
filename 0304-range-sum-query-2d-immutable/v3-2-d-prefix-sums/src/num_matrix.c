#include "num_matrix.h"

#include <stdlib.h>

#include "alloc.h"

struct NumMatrix {
    int width;
    int *prefix; /* prefix[r * width + c] = sum of the first c numbers in the first r rows */
};

NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]) {
    NumMatrix *a = xmalloc(sizeof *a);
    *a = (NumMatrix){n + 1, xcalloc((size_t)((m + 1) * (n + 1)), sizeof(int))};
    for (int r = 1; r <= m; r++) {
        int *row = a->prefix + r * a->width, *above = row - a->width;
        for (int c = 1; c <= n; c++) row[c] = matrix[r - 1][c - 1] + above[c] + row[c - 1] - above[c - 1];
    }
    return a;
}

int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2) {
    const int *above = a->prefix + row1 * a->width, *last = a->prefix + (row2 + 1) * a->width;
    return last[col2 + 1] - above[col2 + 1] - last[col1] + above[col1];
}

void num_matrix_free(NumMatrix *a) {
    free(a->prefix);
    free(a);
}
