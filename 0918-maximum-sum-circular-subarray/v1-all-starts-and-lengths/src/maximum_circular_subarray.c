#include "maximum_circular_subarray.h"

#include "util.h"

int max_subarray_sum_circular(const int *nums, int n) {
    int best = nums[0];
    for (int start = 0; start < n; start++) {
        int sum = 0;
        for (int length = 0; length < n; length++) {
            sum += nums[(start + length) % n];
            best = imax(best, sum);
        }
    }
    return best;
}
