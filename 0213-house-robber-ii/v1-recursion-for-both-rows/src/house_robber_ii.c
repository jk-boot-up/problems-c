#include "house_robber_ii.h"

#include "util.h"

static int best(const int *nums, int from, int end) {
    if (from >= end) return 0;
    return imax(nums[from] + best(nums, from + 2, end), best(nums, from + 1, end));
}

int rob(const int *nums, int n) {
    if (n == 1) return nums[0];
    return imax(best(nums, 0, n - 1), best(nums, 1, n));
}
