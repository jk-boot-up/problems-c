#include "target_sum.h"

static int count(const int *nums, int n, int i, int left) {
    if (i == n) return left == 0;
    return count(nums, n, i + 1, left - nums[i]) + count(nums, n, i + 1, left + nums[i]);
}

int find_target_sum_ways(const int *nums, int n, int target) {
    return count(nums, n, 0, target);
}
