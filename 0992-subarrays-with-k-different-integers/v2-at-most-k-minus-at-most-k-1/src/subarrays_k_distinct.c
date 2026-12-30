#include "subarrays_k_distinct.h"

#include <stdlib.h>

#include "alloc.h"

/* Returns the number of contiguous parts with at most k different numbers. */
static int at_most(const int *nums, int n, int k) {
    int *count = xcalloc((size_t)n + 1, sizeof *count), left = 0, distinct = 0, total = 0;
    for (int right = 0; right < n; right++) {
        distinct += count[nums[right]]++ == 0;
        while (distinct > k) distinct -= --count[nums[left++]] == 0;
        total += right - left + 1;
    }
    free(count);
    return total;
}

int subarrays_with_k_distinct(const int *nums, int n, int k) { return at_most(nums, n, k) - at_most(nums, n, k - 1); }
