#include "minimum_falling_path_sum.h"

#include <limits.h>

#include "util.h"

static int fall(int n, int m[n][n], int r, int c) {
    if (r == n) return 0;
    int below = INT_MAX;
    for (int next = imax(0, c - 1); next <= imin(n - 1, c + 1); next++) below = imin(below, fall(n, m, r + 1, next));
    return m[r][c] + below;
}

int min_falling_path_sum(int n, int matrix[n][n]) {
    int best = INT_MAX;
    for (int c = 0; c < n; c++) best = imin(best, fall(n, matrix, 0, c));
    return best;
}
