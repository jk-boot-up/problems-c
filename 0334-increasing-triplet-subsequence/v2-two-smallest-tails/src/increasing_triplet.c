#include "increasing_triplet.h"

#include <limits.h>
#include <stdbool.h>

bool increasing_triplet(const int *nums, int n) {
    int first = INT_MAX, second = INT_MAX; /* smallest end of an increasing row of one and of two values */
    for (int i = 0; i < n; i++) {
        if (nums[i] <= first) first = nums[i];
        else if (nums[i] <= second) second = nums[i];
        else return true;
    }
    return false;
}
