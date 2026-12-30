#include "pacific_atlantic_water_flow.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Marks the cells from which water reaches one ocean, walking uphill from its shore: one row and one column. */
static bool *reach(int m, int n, int h[m][n], int shore_row, int shore_column) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue); /* cells as r * n + c */
    int head = 0, tail = 0;
    for (int i = 0; i < m * n; i++) {
        if (i / n != shore_row && i % n != shore_column) continue;
        seen[i] = true;
        queue[tail++] = i;
    }
    while (head < tail) {
        int row = queue[head] / n, column = queue[head] % n;
        head++;
        for (int d = 0; d < 4; d++) {
            int r = row + DIRS[d][0], c = column + DIRS[d][1];
            if (r < 0 || r >= m || c < 0 || c >= n || seen[r * n + c] || h[r][c] < h[row][column]) continue;
            seen[r * n + c] = true;
            queue[tail++] = r * n + c;
        }
    }
    free(queue);
    return seen;
}

Vec2 pacific_atlantic(int m, int n, int heights[m][n]) {
    Vec2 out = {0};
    bool *pacific = reach(m, n, heights, 0, 0), *atlantic = reach(m, n, heights, m - 1, n - 1);
    for (int i = 0; i < m * n; i++) {
        if (pacific[i] && atlantic[i]) vec2_push(&out, vec_copy((int[]){i / n, i % n}, 2));
    }
    free(pacific);
    free(atlantic);
    return out;
}
