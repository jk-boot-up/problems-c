#include "safest_path_in_grid.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};

int maximum_safeness_factor(int n, int grid[n][n]) {
    int (*far)[n] = xmalloc((size_t)n * sizeof *far); /* distance to the next thief */
    int *queue = xmalloc((size_t)(n * n) * sizeof *queue), tail = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            far[r][c] = grid[r][c] == 1 ? 0 : -1;
            if (grid[r][c] == 1) queue[tail++] = r * n + c;
        }
    }
    for (int head = 0; head < tail; head++) {
        int row = queue[head] / n, col = queue[head] % n;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || far[r][c] >= 0) continue;
            far[r][c] = far[row][col] + 1;
            queue[tail++] = r * n + c;
        }
    }
    Heap heap = {0}; /* the safest cell on top; its number is the value */
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    heap_push(&heap, -far[0][0], 0, 0);
    seen[0] = true;
    int safeness;
    while (true) {
        HeapItem item = heap_pop(&heap);
        int row = (int)item.value / n, col = (int)item.value % n;
        safeness = (int)-item.key;
        if (item.value == n * n - 1) break;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = col + DIRS[d][1];
            if (r < 0 || c < 0 || r == n || c == n || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            heap_push(&heap, -imin(safeness, far[r][c]), 0, r * n + c);
        }
    }
    heap_free(&heap);
    free(far);
    free(queue);
    free(seen);
    return safeness;
}
