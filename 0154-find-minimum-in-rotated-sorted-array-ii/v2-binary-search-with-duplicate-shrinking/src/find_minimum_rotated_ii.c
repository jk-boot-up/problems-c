#include "find_minimum_rotated_ii.h"

int find_min(const int *nums, int n) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) lo = mid + 1;
        else if (nums[mid] < nums[hi]) hi = mid;
        else hi--; /* nums[mid] is the same number */
    }
    return nums[lo];
}
