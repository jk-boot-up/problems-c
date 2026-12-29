#include "bounded_maximum.h"

/* Returns the number of contiguous parts without a number above the limit. */
static int at_most(const int *nums, int n, int limit) {
    int total = 0, run = 0;
    for (int i = 0; i < n; i++) {
        run = nums[i] <= limit ? run + 1 : 0;
        total += run;
    }
    return total;
}

int num_subarray_bounded_max(const int *nums, int n, int left, int right) {
    return at_most(nums, n, right) - at_most(nums, n, left - 1);
}
