#include "grid_queries.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static const int DIRS[4][2] = {{-1, 0}, {0, -1}, {0, 1}, {1, 0}};

void max_points(int m, int n, int grid[m][n], const int *queries, int k, int *out) {
    int (*order)[2] = xmalloc((size_t)k * sizeof *order), points = 0; /* {query, index} */
    for (int q = 0; q < k; q++) {
        order[q][0] = queries[q];
        order[q][1] = q;
    }
    qsort(order, (size_t)k, sizeof *order, cmp_first);
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    Heap border = {0}; /* number and cell r * n + c */
    heap_push(&border, grid[0][0], 0, 0);
    seen[0] = true;
    for (int q = 0; q < k; q++) {
        while (border.len > 0 && heap_top(&border).key < order[q][0]) {
            int cell = (int)heap_pop(&border).value;
            points++;
            for (int d = 0; d < 4; d++) {
                int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
                if (r < 0 || c < 0 || r == m || c == n || seen[r * n + c]) continue;
                seen[r * n + c] = true;
                heap_push(&border, grid[r][c], 0, r * n + c);
            }
        }
        out[order[q][1]] = points;
    }
    free(order);
    free(seen);
    heap_free(&border);
}
