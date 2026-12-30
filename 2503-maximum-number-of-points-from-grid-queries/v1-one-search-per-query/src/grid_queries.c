#include "grid_queries.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

static int reach(int m, int n, int grid[m][n], int limit) {
    if (grid[0][0] >= limit) return 0;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), tail = 0; /* cells as r * n + c */
    seen[0] = true;
    queue[tail++] = 0;
    for (int head = 0; head < tail; head++) {
        for (int d = 0; d < 4; d++) {
            int r = queue[head] / n + DIRS[d][0], c = queue[head] % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c] || grid[r][c] >= limit) continue;
            seen[r * n + c] = true;
            queue[tail++] = r * n + c;
        }
    }
    free(seen);
    free(queue);
    return tail;
}

void max_points(int m, int n, int grid[m][n], const int *queries, int k, int *out) {
    for (int q = 0; q < k; q++) out[q] = reach(m, n, grid, queries[q]);
}
