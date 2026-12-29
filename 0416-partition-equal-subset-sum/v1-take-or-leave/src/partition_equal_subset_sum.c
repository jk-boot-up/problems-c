#include "partition_equal_subset_sum.h"

#include <stdbool.h>

static bool reach(const int *nums, int n, int i, int left) {
    if (left == 0) return true;
    if (left < 0 || i == n) return false;
    return reach(nums, n, i + 1, left - nums[i]) || reach(nums, n, i + 1, left);
}

bool can_partition(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    return total % 2 == 0 && reach(nums, n, 0, total / 2);
}
