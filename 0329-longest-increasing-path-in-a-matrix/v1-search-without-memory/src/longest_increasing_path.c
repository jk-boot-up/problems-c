#include "longest_increasing_path.h"

#include <limits.h>

#include "util.h"

static int longest(int m, int n, int matrix[m][n], int r, int c, long long previous) {
    if (r < 0 || c < 0 || r == m || c == n || matrix[r][c] <= previous) return 0;
    int value = matrix[r][c];
    int vertical = imax(longest(m, n, matrix, r - 1, c, value), longest(m, n, matrix, r + 1, c, value));
    int horizontal = imax(longest(m, n, matrix, r, c - 1, value), longest(m, n, matrix, r, c + 1, value));
    return 1 + imax(vertical, horizontal);
}

int longest_increasing_path(int m, int n, int matrix[m][n]) {
    int best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, longest(m, n, matrix, r, c, LLONG_MIN));
    }
    return best;
}
