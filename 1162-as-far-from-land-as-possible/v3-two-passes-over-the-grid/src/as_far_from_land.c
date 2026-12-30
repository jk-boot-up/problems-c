#include "as_far_from_land.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_distance(int n, int grid[n][n]) {
    int far = 2 * n, best = 0;
    int (*d)[n + 2] = xmalloc((size_t)(n + 2) * sizeof *d); /* with a border around the grid */
    for (int r = 0; r < n + 2; r++) {
        for (int c = 0; c < n + 2; c++) d[r][c] = far;
    }
    for (int r = 1; r <= n; r++) {
        for (int c = 1; c <= n; c++) d[r][c] = grid[r - 1][c - 1] == 1 ? 0 : 1 + imin(d[r - 1][c], d[r][c - 1]);
    }
    for (int r = n; r >= 1; r--) {
        for (int c = n; c >= 1; c--) {
            d[r][c] = imin(d[r][c], 1 + imin(d[r + 1][c], d[r][c + 1]));
            best = imax(best, d[r][c]);
        }
    }
    free(d);
    return best == 0 || best >= far ? -1 : best;
}
