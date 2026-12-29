#include "maximum_subarray.h"

#include "util.h"

int max_sub_array(const int *nums, int n) {
    int cur = nums[0], best = nums[0];
    for (int i = 1; i < n; i++) {
        cur = imax(nums[i], cur + nums[i]);
        best = imax(best, cur);
    }
    return best;
}
