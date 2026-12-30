#include "largest_rearranged_submatrix.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int largest_submatrix(int m, int n, int matrix[m][n]) {
    int *height = xcalloc((size_t)n, sizeof *height), best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) height[c] = matrix[r][c] == 0 ? 0 : height[c] + 1;
        int *sorted = copy_ints(height, n);
        sort_ints(sorted, n);
        for (int i = 0; i < n; i++) best = imax(best, sorted[i] * (n - i));
        free(sorted);
    }
    free(height);
    return best;
}
