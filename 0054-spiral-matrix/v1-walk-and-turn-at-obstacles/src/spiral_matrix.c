#include "spiral_matrix.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

int *spiral_order(int m, int n, int matrix[m][n]) {
    int r = 0, c = 0, dr = 0, dc = 1;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *out = xmalloc((size_t)(m * n) * sizeof *out);
    for (int i = 0; i < m * n; i++) {
        out[i] = matrix[r][c];
        seen[r * n + c] = true;
        int a = r + dr, b = c + dc;
        if (a < 0 || b < 0 || a == m || b == n || seen[a * n + b]) { /* turn right */
            int t = dr;
            dr = dc;
            dc = -t;
        }
        r += dr;
        c += dc;
    }
    free(seen);
    return out;
}
