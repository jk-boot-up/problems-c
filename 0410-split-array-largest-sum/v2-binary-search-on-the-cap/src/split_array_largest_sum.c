#include "split_array_largest_sum.h"

#include "util.h"

/* Number of parts needed if no sum may exceed cap. */
static int pieces(const int *nums, int n, int cap) {
    int count = 1, sum = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] > cap - sum) {
            count++;
            sum = 0;
        }
        sum += nums[i];
    }
    return count;
}

int split_array(const int *nums, int n, int k) {
    int lo = 0, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imax(lo, nums[i]);
        hi += nums[i];
    }
    while (lo < hi) {
        int cap = lo + (hi - lo) / 2;
        if (pieces(nums, n, cap) <= k) hi = cap; else lo = cap + 1;
    }
    return lo;
}
