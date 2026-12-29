#include "positive_negative_count.h"

#include "util.h"

static int first_at_least(const int *nums, int n, int target) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] >= target) hi = mid; else lo = mid + 1;
    }
    return lo;
}

int maximum_count(const int *nums, int n) { return imax(first_at_least(nums, n, 0), n - first_at_least(nums, n, 1)); }
