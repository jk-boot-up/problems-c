#include "binary_subarrays_with_sum.h"

/* Returns the number of contiguous parts with a sum of at most k. */
static int at_most(const int *nums, int n, int k) {
    if (k < 0) return 0;
    int count = 0, sum = 0;
    for (int from = 0, to = 0; to < n; to++) {
        sum += nums[to];
        while (sum > k) sum -= nums[from++];
        count += to - from + 1;
    }
    return count;
}

int num_subarrays_with_sum(const int *nums, int n, int goal) {
    return at_most(nums, n, goal) - at_most(nums, n, goal - 1);
}
