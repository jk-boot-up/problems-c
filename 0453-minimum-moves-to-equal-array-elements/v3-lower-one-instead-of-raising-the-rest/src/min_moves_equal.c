#include "min_moves_equal.h"

#include <limits.h>

#include "util.h"

int min_moves(const int *nums, int n) {
    long long sum = 0;
    int min = INT_MAX;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        min = imin(min, nums[i]);
    }
    return (int)(sum - (long long)min * n);
}
