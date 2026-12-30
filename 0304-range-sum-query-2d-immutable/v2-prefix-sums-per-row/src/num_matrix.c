#include "num_matrix.h"

#include <stdlib.h>

#include "alloc.h"

struct NumMatrix {
    int width;
    int *sums; /* sums[r * width + c] = sum of the first c numbers in row r */
};

NumMatrix *num_matrix_create(int m, int n, int matrix[m][n]) {
    NumMatrix *a = xmalloc(sizeof *a);
    *a = (NumMatrix){n + 1, xcalloc((size_t)(m * (n + 1)), sizeof(int))};
    for (int r = 0; r < m; r++) {
        int *row = a->sums + r * a->width;
        for (int c = 0; c < n; c++) row[c + 1] = row[c] + matrix[r][c];
    }
    return a;
}

int num_matrix_sum_region(const NumMatrix *a, int row1, int col1, int row2, int col2) {
    int sum = 0;
    for (int r = row1; r <= row2; r++) sum += a->sums[r * a->width + col2 + 1] - a->sums[r * a->width + col1];
    return sum;
}

void num_matrix_free(NumMatrix *a) {
    free(a->sums);
    free(a);
}
