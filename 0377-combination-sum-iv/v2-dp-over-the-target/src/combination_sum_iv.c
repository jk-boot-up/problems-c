#include "combination_sum_iv.h"

#include <stdlib.h>

#include "alloc.h"

int combination_sum4(const int *nums, int n, int target) {
    unsigned *ways = xcalloc((size_t)target + 1, sizeof *ways); /* unused values may be too large; unsigned ones wrap around */
    ways[0] = 1;
    for (int t = 1; t <= target; t++) {
        for (int i = 0; i < n; i++) {
            if (nums[i] <= t) ways[t] += ways[t - nums[i]];
        }
    }
    int result = (int)ways[target];
    free(ways);
    return result;
}
