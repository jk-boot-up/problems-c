#include "shortest_path_binary_matrix.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int shortest_path_binary_matrix(int n, int grid[n][n]) {
    if (grid[0][0] == 1 || grid[n - 1][n - 1] == 1) return -1;
    int *dist = xcalloc((size_t)(n * n), sizeof *dist); /* 0 = not reached yet */
    int *queue = xmalloc((size_t)(n * n) * sizeof *queue), head = 0, tail = 0;
    dist[0] = 1;
    queue[tail++] = 0;
    while (head < tail && dist[n * n - 1] == 0) {
        int cell = queue[head++], row = cell / n, column = cell % n;
        for (int r = imax(0, row - 1); r <= imin(n - 1, row + 1); r++) {
            for (int c = imax(0, column - 1); c <= imin(n - 1, column + 1); c++) {
                if (grid[r][c] == 1 || dist[r * n + c] != 0) continue;
                dist[r * n + c] = dist[cell] + 1;
                queue[tail++] = r * n + c;
            }
        }
    }
    int result = dist[n * n - 1] == 0 ? -1 : dist[n * n - 1];
    free(dist);
    free(queue);
    return result;
}
