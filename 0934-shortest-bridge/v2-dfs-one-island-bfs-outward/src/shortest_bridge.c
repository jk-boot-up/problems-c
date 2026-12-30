#include "shortest_bridge.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Marks the island at (r, c) and puts its cells in the queue. */
static void fill(int n, int grid[n][n], bool *seen, int r, int c, int *queue, int *tail) {
    if (r < 0 || c < 0 || r == n || c == n || grid[r][c] == 0 || seen[r * n + c]) return;
    seen[r * n + c] = true;
    queue[(*tail)++] = r * n + c;
    for (int d = 0; d < 4; d++) fill(n, grid, seen, r + DIRS[d][0], c + DIRS[d][1], queue, tail);
}

int shortest_bridge(int n, int grid[n][n]) {
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    int *queue = xmalloc((size_t)(n * n) * sizeof *queue), head = 0, tail = 0, result = -1;
    for (int i = 0; i < n * n && tail == 0; i++) fill(n, grid, seen, i / n, i % n, queue, &tail);
    for (int flips = 0; head < tail && result < 0; flips++) {
        for (int level_end = tail; head < level_end && result < 0; head++) {
            for (int d = 0; d < 4; d++) {
                int r = queue[head] / n + DIRS[d][0], c = queue[head] % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == n || c == n || seen[r * n + c]) continue;
                if (grid[r][c] == 1) result = flips;
                seen[r * n + c] = true;
                queue[tail++] = r * n + c;
            }
        }
    }
    free(seen);
    free(queue);
    return result;
}
