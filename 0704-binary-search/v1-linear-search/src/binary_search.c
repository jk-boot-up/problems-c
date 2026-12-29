#include "binary_search.h"

int search(const int *nums, int n, int target) {
    for (int i = 0; i < n && nums[i] <= target; i++) {
        if (nums[i] == target) return i;
    }
    return -1;
}
