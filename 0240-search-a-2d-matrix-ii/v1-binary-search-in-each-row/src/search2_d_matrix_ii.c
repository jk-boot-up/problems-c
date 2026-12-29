#include "search2_d_matrix_ii.h"

#include <stdbool.h>
#include <stdlib.h>

#include "util.h"

bool search_matrix(int m, int n, int matrix[m][n], int target) {
    for (int r = 0; r < m && matrix[r][0] <= target; r++) {
        if (bsearch(&target, matrix[r], (size_t)n, sizeof(int), cmp_int)) return true;
    }
    return false;
}
