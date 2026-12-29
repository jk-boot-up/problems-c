#include "minimum_size_subarray_sum.h"

#include <limits.h>

#include "util.h"

int min_sub_array_len(int target, const int *nums, int n) {
    int left = 0, sum = 0, best = INT_MAX;
    for (int right = 0; right < n; right++) {
        sum += nums[right];
        while (sum >= target) {
            best = imin(best, right - left + 1);
            sum -= nums[left++];
        }
    }
    return best == INT_MAX ? 0 : best;
}
