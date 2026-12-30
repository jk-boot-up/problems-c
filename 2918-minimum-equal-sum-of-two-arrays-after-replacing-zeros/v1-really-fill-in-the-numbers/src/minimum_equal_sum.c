#include "minimum_equal_sum.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

/* Returns a copy with 1 instead of 0 and adds its numbers to sum. The caller frees it. */
static long long *fill(const int *nums, int n, long long *sum) {
    long long *filled = xmalloc((size_t)n * sizeof *filled);
    for (int i = 0; i < n; i++) *sum += filled[i] = nums[i] == 0 ? 1 : nums[i];
    return filled;
}

long long min_sum(const int *nums1, int m, const int *nums2, int n) {
    long long sum1 = 0, sum2 = 0, result = 0, *a = fill(nums1, m, &sum1), *b = fill(nums2, n, &sum2);
    bool first = sum1 < sum2;
    const int *nums = first ? nums1 : nums2;
    long long *smaller = first ? a : b, missing = llabs(sum1 - sum2);
    int size = first ? m : n, zero = size - 1;
    while (zero >= 0 && nums[zero] != 0) zero--;
    if (missing > 0 && zero < 0) {
        result = -1;
    } else {
        if (missing > 0) smaller[zero] += missing;
        for (int i = 0; i < size; i++) result += smaller[i];
    }
    free(a);
    free(b);
    return result;
}
