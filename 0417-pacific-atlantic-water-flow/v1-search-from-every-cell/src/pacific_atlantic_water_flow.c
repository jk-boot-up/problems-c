#include "pacific_atlantic_water_flow.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

/* Returns the oceans that can be reached: 1 for the Pacific, 2 for the Atlantic, 3 for both. */
static int flow(int m, int n, int h[m][n], int r, int c, bool seen[m][n]) {
    seen[r][c] = true;
    int oceans = r == 0 || c == 0 ? 1 : 0;
    if (r == m - 1 || c == n - 1) oceans |= 2;
    for (int d = 0; d < 4; d++) {
        int a = r + DIRS[d][0], b = c + DIRS[d][1];
        if (a < 0 || b < 0 || a == m || b == n || seen[a][b] || h[a][b] > h[r][c]) continue;
        oceans |= flow(m, n, h, a, b, seen);
    }
    return oceans;
}

Vec2 pacific_atlantic(int m, int n, int heights[m][n]) {
    Vec2 out = {0};
    bool (*seen)[n] = xmalloc((size_t)m * sizeof *seen);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            memset(seen, 0, (size_t)m * sizeof *seen);
            if (flow(m, n, heights, r, c, seen) == 3) vec2_push(&out, vec_copy((int[]){r, c}, 2));
        }
    }
    free(seen);
    return out;
}
