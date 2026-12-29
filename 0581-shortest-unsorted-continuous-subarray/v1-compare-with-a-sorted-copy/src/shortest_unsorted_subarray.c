#include "shortest_unsorted_subarray.h"

#include <stdlib.h>

#include "util.h"

int find_unsorted_subarray(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), lo = 0, hi = n - 1;
    sort_ints(sorted, n);
    while (lo <= hi && nums[lo] == sorted[lo]) lo++;
    while (hi >= lo && nums[hi] == sorted[hi]) hi--;
    free(sorted);
    return hi - lo + 1;
}
