#include "min_difference_with_distance.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

int min_absolute_difference(const int *nums, int n, int x) {
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        for (int j = i + x; j < n; j++) best = imin(best, abs(nums[i] - nums[j]));
    }
    return best;
}
