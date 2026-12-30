#include "number_of_closed_islands.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Turns the island at this cell into water; stack has room for all cells. */
static void sink(int m, int n, int g[m][n], int start, int *stack) {
    int size = 0;
    g[start / n][start % n] = 1;
    stack[size++] = start;
    while (size > 0) {
        int cell = stack[--size];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r >= m || c >= n || g[r][c] != 0) continue;
            g[r][c] = 1;
            stack[size++] = r * n + c;
        }
    }
}

int closed_island(int m, int n, int grid[m][n]) {
    int (*g)[n] = xmalloc((size_t)m * sizeof *g), *stack = xmalloc((size_t)(m * n) * sizeof *stack), count = 0;
    memcpy(g, grid, (size_t)m * sizeof *g);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            bool border = r == 0 || c == 0 || r == m - 1 || c == n - 1;
            if (border && g[r][c] == 0) sink(m, n, g, r * n + c, stack);
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 0) continue;
            count++;
            sink(m, n, g, r * n + c, stack);
        }
    }
    free(g);
    free(stack);
    return count;
}
