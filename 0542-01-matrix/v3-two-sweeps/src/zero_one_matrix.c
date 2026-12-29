#include "zero_one_matrix.h"

#include "util.h"

void update_matrix(int m, int n, int mat[m][n], int d[m][n]) {
    for (int r = 0; r < m; r++) { /* zeros above and left */
        for (int c = 0; c < n; c++) {
            d[r][c] = mat[r][c] == 0 ? 0 : m + n;
            if (r > 0) d[r][c] = imin(d[r][c], d[r - 1][c] + 1);
            if (c > 0) d[r][c] = imin(d[r][c], d[r][c - 1] + 1);
        }
    }
    for (int r = m - 1; r >= 0; r--) { /* zeros below and right */
        for (int c = n - 1; c >= 0; c--) {
            if (r < m - 1) d[r][c] = imin(d[r][c], d[r + 1][c] + 1);
            if (c < n - 1) d[r][c] = imin(d[r][c], d[r][c + 1] + 1);
        }
    }
}
