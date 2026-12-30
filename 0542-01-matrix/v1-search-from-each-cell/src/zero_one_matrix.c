#include "zero_one_matrix.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

/* queue and far have room for all cells. */
static int nearest(int m, int n, int mat[m][n], int start, int *queue, int *far) {
    int head = 0, tail = 0;
    for (int i = 0; i < m * n; i++) far[i] = -1; /* not seen */
    far[start] = 0;
    queue[tail++] = start;
    while (true) {
        int cell = queue[head++];
        if (mat[cell / n][cell % n] == 0) return far[cell];
        for (int i = 0; i < 4; i++) {
            int r = cell / n + DIRS[i][0], c = cell % n + DIRS[i][1];
            if (r < 0 || c < 0 || r == m || c == n || far[r * n + c] >= 0) continue;
            far[r * n + c] = far[cell] + 1;
            queue[tail++] = r * n + c;
        }
    }
}

void update_matrix(int m, int n, int mat[m][n], int d[m][n]) {
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), *far = xmalloc((size_t)(m * n) * sizeof *far);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) d[r][c] = nearest(m, n, mat, r * n + c, queue, far);
    }
    free(queue);
    free(far);
}
