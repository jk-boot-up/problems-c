#include "find_minimum_rotated_ii.h"

int find_min(const int *nums, int n) {
    for (int i = 1; i < n; i++) {
        if (nums[i] < nums[i - 1]) return nums[i];
    }
    return nums[0];
}
