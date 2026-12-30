#include "making_a_large_island.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/* Writes the number of the island to all its cells and returns its size. */
static int fill(int n, int g[n][n], int r, int c, int id) {
    if (r < 0 || c < 0 || r == n || c == n || g[r][c] != 1) return 0;
    g[r][c] = id;
    return 1 + fill(n, g, r + 1, c, id) + fill(n, g, r - 1, c, id) + fill(n, g, r, c + 1, id) + fill(n, g, r, c - 1, id);
}

int largest_island(int n, int grid[n][n]) {
    int (*g)[n] = xmalloc((size_t)n * sizeof *g), best = 0;
    Vec size = {0}; /* of each island; the numbers start at 2 */
    memcpy(g, grid, (size_t)n * sizeof *g);
    vec_push(&size, 0);
    vec_push(&size, 0);
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 1) continue;
            vec_push(&size, fill(n, g, r, c, size.len));
            best = imax(best, vec_top(&size));
        }
    }
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (g[r][c] != 0) continue;
            int total = 1, ids[4] = {0};
            for (int d = 0; d < 4; d++) {
                int a = r + DIRS[d][0], b = c + DIRS[d][1];
                ids[d] = a < 0 || b < 0 || a == n || b == n ? 0 : g[a][b];
                bool counted = false;
                for (int k = 0; k < d; k++) counted |= ids[k] == ids[d];
                if (!counted) total += size.data[ids[d]];
            }
            best = imax(best, total);
        }
    }
    free(g);
    vec_free(&size);
    return best;
}
