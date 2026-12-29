#include "search2_d_matrix_ii.h"

#include <stdbool.h>

bool search_matrix(int m, int n, int matrix[m][n], int target) {
    int r = 0, c = n - 1;
    while (r < m && c >= 0) {
        int v = matrix[r][c];
        if (v == target) return true;
        if (v > target) c--; else r++;
    }
    return false;
}
