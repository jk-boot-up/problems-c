#include "toeplitz_matrix.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool is_toeplitz_matrix(int m, int n, int matrix[m][n]) {
    int *value = xmalloc((size_t)(m + n - 1) * sizeof *value); /* first number of each diagonal, or -1 */
    for (int d = 0; d < m + n - 1; d++) value[d] = -1;
    bool equal = true;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            int d = r - c + n - 1;
            if (value[d] < 0) value[d] = matrix[r][c];
            equal &= value[d] == matrix[r][c];
        }
    }
    free(value);
    return equal;
}
