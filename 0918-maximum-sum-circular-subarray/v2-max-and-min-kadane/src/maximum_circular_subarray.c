#include "maximum_circular_subarray.h"

#include "util.h"

int max_subarray_sum_circular(const int *nums, int n) {
    int total = 0, cur_max = 0, cur_min = 0, best = nums[0], worst = nums[0];
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        cur_max = imax(x, cur_max + x);
        best = imax(best, cur_max);
        cur_min = imin(x, cur_min + x);
        worst = imin(worst, cur_min);
        total += x;
    }
    return best < 0 ? best : imax(best, total - worst);
}
