#include "unique_paths_ii.h"

#include <stdlib.h>

#include "alloc.h"

int unique_paths_with_obstacles(int m, int n, int grid[m][n]) {
    int *dp = xcalloc((size_t)n, sizeof *dp);
    dp[0] = 1;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (grid[i][j] == 1) dp[j] = 0;
            else if (j > 0) dp[j] += dp[j - 1];
        }
    }
    int result = dp[n - 1];
    free(dp);
    return result;
}
