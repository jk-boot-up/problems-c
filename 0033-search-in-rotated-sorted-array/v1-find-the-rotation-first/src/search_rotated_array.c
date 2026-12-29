#include "search_rotated_array.h"

int search(const int *nums, int n, int target) {
    int lo = 0, hi = n - 1;
    while (lo < hi) { /* find the smallest value */
        int mid = lo + (hi - lo) / 2;
        if (nums[mid] > nums[hi]) lo = mid + 1;
        else hi = mid;
    }
    int start = lo;
    lo = 0;
    hi = n - 1;
    while (lo <= hi) { /* search as if the array were not rotated */
        int mid = lo + (hi - lo) / 2, index = (start + mid) % n;
        if (nums[index] == target) return index;
        if (nums[index] < target) lo = mid + 1;
        else hi = mid - 1;
    }
    return -1;
}
