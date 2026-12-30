#include "peak_in_grid.h"

#include <stdbool.h>

void find_peak_grid(int m, int n, int mat[m][n], int out[2]) {
    int lo = 0, hi = n - 1;
    while (true) {
        int c = lo + (hi - lo) / 2, r = 0; /* r: row of the largest number in column c */
        for (int i = 1; i < m; i++) {
            if (mat[i][c] > mat[r][c]) r = i;
        }
        if (c > lo && mat[r][c - 1] > mat[r][c]) {
            hi = c - 1;
        } else if (c < hi && mat[r][c + 1] > mat[r][c]) {
            lo = c + 1;
        } else {
            out[0] = r;
            out[1] = c;
            return;
        }
    }
}
