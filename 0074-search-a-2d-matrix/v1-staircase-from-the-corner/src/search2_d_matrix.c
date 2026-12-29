#include "search2_d_matrix.h"

#include <stdbool.h>

bool search_matrix(int m, int n, int matrix[m][n], int target) {
    int r = 0, c = n - 1;
    while (r < m && c >= 0) {
        if (matrix[r][c] == target) return true;
        if (matrix[r][c] > target) c--;
        else r++;
    }
    return false;
}
