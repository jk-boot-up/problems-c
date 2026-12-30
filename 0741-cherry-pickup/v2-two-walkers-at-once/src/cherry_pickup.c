#include "cherry_pickup.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

enum { NONE = -1000000 };

int cherry_pickup(int n, int grid[n][n]) {
    size_t size = (size_t)n * sizeof(int[n]);
    int (*dp)[n] = xmalloc(size), (*next)[n] = xmalloc(size); /* by the rows a <= b of both walkers */
    for (int i = 0; i < n * n; i++) dp[i / n][i % n] = NONE;
    dp[0][0] = grid[0][0];
    for (int t = 1; t <= 2 * n - 2; t++) {
        for (int i = 0; i < n * n; i++) next[i / n][i % n] = NONE;
        for (int a = imax(0, t - n + 1); a <= imin(n - 1, t); a++) {
            for (int b = a; b <= imin(n - 1, t); b++) {
                int ga = grid[a][t - a], gb = grid[b][t - b];
                if (ga < 0 || gb < 0) continue;
                int best = dp[a][b];
                if (a > 0) best = imax(best, imax(dp[a - 1][b], dp[a - 1][b - 1]));
                if (b > a) best = imax(best, dp[a][b - 1]);
                next[a][b] = best + (a == b ? ga : ga + gb);
            }
        }
        memcpy(dp, next, size);
    }
    int cherries = dp[n - 1][n - 1];
    free(dp);
    free(next);
    return imax(0, cherries);
}
