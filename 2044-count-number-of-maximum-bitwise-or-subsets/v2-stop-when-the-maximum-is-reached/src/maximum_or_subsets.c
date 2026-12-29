#include "maximum_or_subsets.h"

static int count(const int *nums, int n, int or, int max) {
    if (or == max) return 1 << n; /* the other numbers do not matter */
    if (n == 0) return 0;
    return count(nums + 1, n - 1, or, max) + count(nums + 1, n - 1, or | nums[0], max);
}

int count_max_or_subsets(const int *nums, int n) {
    int max = 0;
    for (int i = 0; i < n; i++) max |= nums[i];
    return count(nums, n, 0, max);
}
