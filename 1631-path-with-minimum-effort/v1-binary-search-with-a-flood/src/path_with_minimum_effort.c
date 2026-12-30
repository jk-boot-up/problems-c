#include "path_with_minimum_effort.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Returns whether the last cell can be reached without a difference above limit. */
static bool reaches(int m, int n, int h[m][n], int limit) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack), size = 0;
    seen[0] = true;
    stack[size++] = 0;
    while (size > 0) {
        int cell = stack[--size], row = cell / n, column = cell % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = column + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c]) continue;
            if (abs(h[r][c] - h[row][column]) > limit) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    bool result = seen[m * n - 1];
    free(seen);
    free(stack);
    return result;
}

int minimum_effort_path(int m, int n, int heights[m][n]) {
    int lo = 0, hi = 1000000;
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2;
        if (reaches(m, n, heights, limit)) hi = limit; else lo = limit + 1;
    }
    return lo;
}
