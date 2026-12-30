#include "swim_in_rising_water.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int swim_in_water(int n, int grid[n][n]) {
    bool *seen = xcalloc((size_t)(n * n), sizeof *seen);
    Heap heap = {0}; /* highest cell on the way -> the cell reached, as r * n + c */
    heap_push(&heap, grid[0][0], 0, 0);
    seen[0] = true;
    HeapItem cur = heap_pop(&heap);
    while (cur.value != n * n - 1) {
        for (int d = 0; d < 4; d++) {
            int r = (int)cur.value / n + DIRS[d][0], c = (int)cur.value % n + DIRS[d][1];
            if (r < 0 || r >= n || c < 0 || c >= n || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            heap_push(&heap, lmax(cur.key, grid[r][c]), 0, r * n + c);
        }
        cur = heap_pop(&heap);
    }
    free(seen);
    heap_free(&heap);
    return (int)cur.key;
}
