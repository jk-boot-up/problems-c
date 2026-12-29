#include "find_pivot_index.h"

int pivot_index(const int *nums, int n) {
    int total = 0, left = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    for (int i = 0; i < n; i++) {
        if (left == total - left - nums[i]) return i;
        left += nums[i];
    }
    return -1;
}
