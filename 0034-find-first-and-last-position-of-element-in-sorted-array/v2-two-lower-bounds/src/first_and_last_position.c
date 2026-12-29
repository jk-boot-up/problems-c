#include "first_and_last_position.h"

#include <stdbool.h>

/* First index whose value is at least x, or n. */
static int lower(const int *nums, int n, long long x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void search_range(const int *nums, int n, int target, int out[2]) {
    int first = lower(nums, n, target);
    bool present = first < n && nums[first] == target;
    out[0] = present ? first : -1;
    out[1] = present ? lower(nums, n, (long long)target + 1) - 1 : -1;
}
