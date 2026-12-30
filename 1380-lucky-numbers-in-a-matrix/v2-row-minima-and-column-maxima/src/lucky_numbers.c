#include "lucky_numbers.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

Vec lucky_numbers(int m, int n, int matrix[m][n]) {
    int *row_min = xmalloc((size_t)m * sizeof *row_min), *col_max = xmalloc((size_t)n * sizeof *col_max);
    for (int r = 0; r < m; r++) row_min[r] = INT_MAX;
    for (int c = 0; c < n; c++) col_max[c] = INT_MIN;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            row_min[r] = imin(row_min[r], matrix[r][c]);
            col_max[c] = imax(col_max[c], matrix[r][c]);
        }
    }
    Vec lucky = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (row_min[r] == col_max[c]) vec_push(&lucky, row_min[r]);
        }
    }
    free(row_min);
    free(col_max);
    return lucky;
}
