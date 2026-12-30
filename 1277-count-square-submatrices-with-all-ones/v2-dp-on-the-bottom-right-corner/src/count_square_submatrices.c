#include "count_square_submatrices.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int count_squares(int m, int n, int matrix[m][n]) {
    int *side = xcalloc((size_t)n + 1, sizeof *side), total = 0; /* largest square that ends in each cell of a row */
    for (int r = 0; r < m; r++) {
        int diagonal = 0;
        for (int c = 1; c <= n; c++) {
            int above = side[c];
            side[c] = matrix[r][c - 1] == 0 ? 0 : 1 + imin(diagonal, imin(above, side[c - 1]));
            total += side[c];
            diagonal = above;
        }
    }
    free(side);
    return total;
}
