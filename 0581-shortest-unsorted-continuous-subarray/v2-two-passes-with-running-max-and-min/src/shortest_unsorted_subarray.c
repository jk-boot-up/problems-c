#include "shortest_unsorted_subarray.h"

#include <limits.h>

#include "util.h"

int find_unsorted_subarray(const int *nums, int n) {
    int start = 0, end = -1, max = INT_MIN, min = INT_MAX;
    for (int i = 0; i < n; i++) {
        max = imax(max, nums[i]);
        if (nums[i] < max) end = i; /* a larger number stands in front */
    }
    for (int i = n - 1; i >= 0; i--) {
        min = imin(min, nums[i]);
        if (nums[i] > min) start = i; /* a smaller number stands behind */
    }
    return end - start + 1;
}
