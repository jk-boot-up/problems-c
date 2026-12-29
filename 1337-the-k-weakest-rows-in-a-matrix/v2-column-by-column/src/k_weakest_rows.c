#include "k_weakest_rows.h"

#include <stdbool.h>

void k_weakest_rows(int m, int n, int mat[m][n], int k, int *out) {
    int found = 0;
    for (int c = 0; c <= n; c++) {
        for (int r = 0; r < m && found < k; r++) {
            bool ends_here = (c == n || mat[r][c] == 0) && (c == 0 || mat[r][c - 1] == 1);
            if (ends_here) out[found++] = r;
        }
    }
}
