#include "search2_d_matrix.h"

#include <stdbool.h>

bool search_matrix(int m, int n, int matrix[m][n], int target) {
    int lo = 0, hi = m * n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2, v = matrix[mid / n][mid % n];
        if (v == target) return true;
        if (v < target) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}
