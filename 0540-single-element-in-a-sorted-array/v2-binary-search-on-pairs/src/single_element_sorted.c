#include "single_element_sorted.h"

int single_non_duplicate(const int *nums, int n) {
    int lo = 0, hi = n - 1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (mid % 2 == 1) mid--;
        if (nums[mid] == nums[mid + 1]) lo = mid + 2; else hi = mid;
    }
    return nums[lo];
}
