#include "cherry_pickup_two.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int cherry_pickup(int m, int n, int grid[m][n]) {
    int (*best)[n] = xmalloc((size_t)n * sizeof *best), (*next)[n] = xmalloc((size_t)n * sizeof *next), max = 0;
    for (int i = 0; i < n * n; i++) best[i / n][i % n] = -1; /* not reachable */
    best[0][n - 1] = grid[0][0] + grid[0][n - 1];
    for (int r = 1; r < m; r++) {
        for (int a = 0; a < n; a++) {
            for (int b = 0; b < n; b++) {
                next[a][b] = -1;
                if (a > b) continue;
                for (int p = imax(0, a - 1); p <= imin(n - 1, a + 1); p++) {
                    for (int q = imax(0, b - 1); q <= imin(n - 1, b + 1); q++) next[a][b] = imax(next[a][b], best[p][q]);
                }
                if (next[a][b] >= 0) next[a][b] += a == b ? grid[r][a] : grid[r][a] + grid[r][b];
            }
        }
        memcpy(best, next, (size_t)n * sizeof *best);
    }
    for (int i = 0; i < n * n; i++) max = imax(max, best[i / n][i % n]);
    free(best);
    free(next);
    return max;
}
