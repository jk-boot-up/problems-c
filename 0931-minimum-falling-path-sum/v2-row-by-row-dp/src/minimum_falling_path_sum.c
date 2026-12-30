#include "minimum_falling_path_sum.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_falling_path_sum(int n, int matrix[n][n]) {
    int *best = copy_ints(matrix[0], n), *next = xmalloc((size_t)n * sizeof *next); /* best path to each cell of a row */
    for (int r = 1; r < n; r++) {
        for (int c = 0; c < n; c++) {
            int above = best[c];
            if (c > 0) above = imin(above, best[c - 1]);
            if (c < n - 1) above = imin(above, best[c + 1]);
            next[c] = matrix[r][c] + above;
        }
        int *t = best;
        best = next;
        next = t;
    }
    int result = INT_MAX;
    for (int c = 0; c < n; c++) result = imin(result, best[c]);
    free(best);
    free(next);
    return result;
}
