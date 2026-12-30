#include "zero_one_matrix.h"

#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

void update_matrix(int m, int n, int mat[m][n], int d[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), tail = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            d[r][c] = mat[r][c] == 0 ? 0 : -1; /* -1: not known yet */
            if (mat[r][c] == 0) queue[tail++] = r * n + c;
        }
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int i = 0; i < 4; i++) {
            int r = row + DIRS[i][0], c = col + DIRS[i][1];
            if (r < 0 || c < 0 || r == m || c == n || d[r][c] >= 0) continue;
            d[r][c] = d[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
    free(queue);
}
