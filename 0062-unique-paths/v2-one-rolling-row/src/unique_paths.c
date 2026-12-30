#include "unique_paths.h"

#include <stdlib.h>

#include "alloc.h"

int unique_paths(int m, int n) {
    int *dp = xmalloc((size_t)n * sizeof *dp);
    for (int j = 0; j < n; j++) dp[j] = 1;
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) dp[j] += dp[j - 1];
    }
    int result = dp[n - 1];
    free(dp);
    return result;
}
