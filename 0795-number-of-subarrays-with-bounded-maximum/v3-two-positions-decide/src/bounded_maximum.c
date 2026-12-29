#include "bounded_maximum.h"

int num_subarray_bounded_max(const int *nums, int n, int left, int right) {
    int total = 0, too_large = -1, enough = -1; /* last indices with a number above right, and of at least left */
    for (int i = 0; i < n; i++) {
        if (nums[i] > right) too_large = i;
        if (nums[i] >= left) enough = i;
        total += enough - too_large;
    }
    return total;
}
