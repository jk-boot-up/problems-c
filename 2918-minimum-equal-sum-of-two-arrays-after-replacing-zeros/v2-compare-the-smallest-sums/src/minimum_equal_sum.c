#include "minimum_equal_sum.h"

#include <stdbool.h>

#include "util.h"

/* Returns the smallest possible sum and stores whether there is a 0. */
static long long smallest(const int *nums, int n, bool *has_zero) {
    long long sum = 0;
    *has_zero = false;
    for (int i = 0; i < n; i++) {
        sum += imax(nums[i], 1);
        if (nums[i] == 0) *has_zero = true;
    }
    return sum;
}

long long min_sum(const int *nums1, int m, const int *nums2, int n) {
    bool zero1, zero2;
    long long a = smallest(nums1, m, &zero1), b = smallest(nums2, n, &zero2);
    if ((a < b && !zero1) || (b < a && !zero2)) return -1;
    return lmax(a, b);
}
