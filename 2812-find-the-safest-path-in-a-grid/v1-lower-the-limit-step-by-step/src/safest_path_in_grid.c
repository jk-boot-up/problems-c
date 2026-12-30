#include "safest_path_in_grid.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static bool reaches(int n, int far[n][n], int limit) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    int *stack = xmalloc((size_t)(n * n) * sizeof *stack), size = 0;
    stack[size++] = 0;
    seen[0] = true;
    while (size > 0) {
        int cell = stack[--size];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || seen[r * n + c] || far[r][c] < limit) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    bool reached = seen[n * n - 1];
    free(seen);
    free(stack);
    return reached;
}

int maximum_safeness_factor(int n, int grid[n][n]) {
    int (*far)[n] = xmalloc((size_t)n * sizeof *far); /* distance to the next thief */
    for (int r = 0; r < n; r++) { /* thieves above and left */
        for (int c = 0; c < n; c++) {
            far[r][c] = grid[r][c] == 1 ? 0 : 2 * n;
            if (r > 0) far[r][c] = imin(far[r][c], far[r - 1][c] + 1);
            if (c > 0) far[r][c] = imin(far[r][c], far[r][c - 1] + 1);
        }
    }
    for (int r = n - 1; r >= 0; r--) { /* thieves below and right */
        for (int c = n - 1; c >= 0; c--) {
            if (r < n - 1) far[r][c] = imin(far[r][c], far[r + 1][c] + 1);
            if (c < n - 1) far[r][c] = imin(far[r][c], far[r][c + 1] + 1);
        }
    }
    int limit = imin(far[0][0], far[n - 1][n - 1]);
    while (!reaches(n, far, limit)) limit--;
    free(far);
    return limit;
}
