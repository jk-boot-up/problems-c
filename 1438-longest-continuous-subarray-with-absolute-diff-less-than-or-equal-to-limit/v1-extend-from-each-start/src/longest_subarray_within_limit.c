#include "longest_subarray_within_limit.h"

#include "util.h"

int longest_subarray(const int *nums, int n, int limit) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int low = nums[start], high = nums[start], end = start;
        for (; end < n; end++) {
            low = imin(low, nums[end]);
            high = imax(high, nums[end]);
            if (high - low > limit) break;
        }
        best = imax(best, end - start);
    }
    return best;
}
