#include "three_parts_minimum_cost.h"

#include <limits.h>

#include "util.h"

int minimum_cost(const int *nums, int n) {
    int best = INT_MAX;
    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j < n; j++) best = imin(best, nums[0] + nums[i] + nums[j]);
    }
    return best;
}
