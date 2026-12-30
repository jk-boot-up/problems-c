#include "making_a_large_island.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int count(int n, int g[n][n], int r, int c, bool seen[n][n]) {
    if (r < 0 || c < 0 || r == n || c == n || g[r][c] == 0 || seen[r][c]) return 0;
    seen[r][c] = true;
    return 1 + count(n, g, r + 1, c, seen) + count(n, g, r - 1, c, seen) + count(n, g, r, c + 1, seen) +
           count(n, g, r, c - 1, seen);
}

int largest_island(int n, int grid[n][n]) {
    bool (*seen)[n] = xmalloc((size_t)n * sizeof *seen);
    int best = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 1) continue;
            memset(seen, 0, (size_t)n * sizeof *seen);
            grid[r][c] = 1;
            best = imax(best, count(n, grid, r, c, seen));
            grid[r][c] = 0;
        }
    }
    free(seen);
    return best == 0 ? n * n : best; /* 0: there is only land */
}
