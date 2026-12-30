#include "trapping_rain_water_ii.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

int trap_rain_water(int m, int n, int height_map[m][n]) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int water = 0;
    Heap wall = {0}; /* level and cell r * n + c */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (r > 0 && c > 0 && r < m - 1 && c < n - 1) continue;
            seen[r * n + c] = true;
            heap_push(&wall, height_map[r][c], 0, r * n + c);
        }
    }
    while (wall.len > 0) {
        HeapItem lowest = heap_pop(&wall);
        int level = (int)lowest.key, cell = (int)lowest.value;
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            water += imax(0, level - height_map[r][c]);
            heap_push(&wall, imax(level, height_map[r][c]), 0, r * n + c);
        }
    }
    free(seen);
    heap_free(&wall);
    return water;
}
