#include "diagonal_traverse.h"

#include <stdbool.h>

#include "util.h"

void find_diagonal_order(int m, int n, int mat[m][n], int *out) {
    for (int d = 0; d < m + n - 1; d++) {
        bool up = d % 2 == 0;
        int r = up ? imin(d, m - 1) : imax(0, d - n + 1);
        for (int c = d - r; r >= 0 && c >= 0 && r < m && c < n; c = d - r) {
            *out++ = mat[r][c];
            r += up ? -1 : 1;
        }
    }
}
