#include "three_parts_minimum_cost.h"

#include <limits.h>

#include "util.h"

int minimum_cost(const int *nums, int n) {
    int first = INT_MAX, second = INT_MAX;
    for (int i = 1; i < n; i++) {
        if (nums[i] < first) {
            second = first;
            first = nums[i];
        } else {
            second = imin(second, nums[i]);
        }
    }
    return nums[0] + first + second;
}
