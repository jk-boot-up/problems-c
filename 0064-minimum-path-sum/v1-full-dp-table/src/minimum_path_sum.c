#include "minimum_path_sum.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_path_sum(int m, int n, int grid[m][n]) {
    int (*dp)[n] = xmalloc((size_t)m * sizeof *dp);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int best = (i == 0 && j == 0) ? 0 : INT_MAX;
            if (i > 0) best = imin(best, dp[i - 1][j]);
            if (j > 0) best = imin(best, dp[i][j - 1]);
            dp[i][j] = best + grid[i][j];
        }
    }
    int result = dp[m - 1][n - 1];
    free(dp);
    return result;
}
