#include "minimum_path_sum.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_path_sum(int m, int n, int grid[m][n]) {
    int *dp = xmalloc((size_t)n * sizeof *dp);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i == 0 && j == 0) dp[j] = grid[0][0];
            else if (i == 0) dp[j] = dp[j - 1] + grid[i][j];
            else if (j == 0) dp[j] = dp[j] + grid[i][j];
            else dp[j] = imin(dp[j], dp[j - 1]) + grid[i][j];
        }
    }
    int result = dp[n - 1];
    free(dp);
    return result;
}
