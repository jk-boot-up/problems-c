#include "longest_monotonic_subarray.h"

#include "util.h"

int longest_monotonic_subarray(const int *nums, int n) {
    int up = 1, down = 1, best = 1;
    for (int i = 1; i < n; i++) {
        up = nums[i] > nums[i - 1] ? up + 1 : 1;
        down = nums[i] < nums[i - 1] ? down + 1 : 1;
        best = imax(best, imax(up, down));
    }
    return best;
}
