#include "transpose_matrix.h"

#include "util.h"

enum { BLOCK = 32 };

void transpose(int m, int n, int matrix[m][n], int out[n][m]) {
    for (int top = 0; top < m; top += BLOCK) {
        for (int left = 0; left < n; left += BLOCK) {
            for (int r = top; r < imin(m, top + BLOCK); r++) {
                for (int c = left; c < imin(n, left + BLOCK); c++) out[c][r] = matrix[r][c];
            }
        }
    }
}
