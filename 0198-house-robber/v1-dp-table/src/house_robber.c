#include "house_robber.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int rob(const int *nums, int n) {
    int *dp = xcalloc((size_t)n + 1, sizeof *dp); /* dp[i] = best using the first i houses */
    dp[1] = nums[0];
    for (int i = 2; i <= n; i++) {
        dp[i] = imax(dp[i - 1], dp[i - 2] + nums[i - 1]);
    }
    int best = dp[n];
    free(dp);
    return best;
}
