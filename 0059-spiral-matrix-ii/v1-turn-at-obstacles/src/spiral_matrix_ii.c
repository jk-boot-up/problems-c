#include "spiral_matrix_ii.h"

#include <stdlib.h>
#include <string.h>

void generate_matrix(int n, int matrix[n][n]) {
    memset(matrix, 0, (size_t)n * sizeof *matrix); /* 0 = empty */
    int r = 0, c = 0, dr = 0, dc = 1;
    for (int value = 1; value <= n * n; value++) {
        matrix[r][c] = value;
        int a = r + dr, b = c + dc;
        if (a < 0 || b < 0 || a == n || b == n || matrix[a][b] != 0) { /* turn right */
            int t = dr;
            dr = dc;
            dc = -t;
        }
        r += dr;
        c += dc;
    }
}
