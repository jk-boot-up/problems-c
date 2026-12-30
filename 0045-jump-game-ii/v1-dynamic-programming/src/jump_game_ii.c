#include "jump_game_ii.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int jump(const int *nums, int n) {
    int *dp = xmalloc((size_t)n * sizeof *dp);
    for (int i = 0; i < n; i++) dp[i] = INT_MAX;
    dp[0] = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j <= imin(n - 1, i + nums[i]); j++) {
            dp[j] = imin(dp[j], dp[i] + 1);
        }
    }
    int jumps = dp[n - 1];
    free(dp);
    return jumps;
}
