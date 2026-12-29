#include "maximum_absolute_sum.h"

#include "util.h"

int max_absolute_sum(const int *nums, int n) {
    int prefix = 0, min = 0, max = 0;
    for (int i = 0; i < n; i++) {
        prefix += nums[i];
        min = imin(min, prefix);
        max = imax(max, prefix);
    }
    return max - min;
}
