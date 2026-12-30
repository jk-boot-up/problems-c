#include "combination_sum_iv.h"

#include <stdlib.h>

#include "alloc.h"

static int count(const int *nums, int n, int rest, int *memo) {
    if (rest == 0) return 1;
    if (memo[rest] >= 0) return memo[rest];
    int ways = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] <= rest) ways += count(nums, n, rest - nums[i], memo);
    }
    return memo[rest] = ways;
}

int combination_sum4(const int *nums, int n, int target) {
    int *memo = xmalloc((size_t)(target + 1) * sizeof *memo);
    for (int i = 0; i <= target; i++) memo[i] = -1; /* not known yet */
    int result = count(nums, n, target, memo);
    free(memo);
    return result;
}
