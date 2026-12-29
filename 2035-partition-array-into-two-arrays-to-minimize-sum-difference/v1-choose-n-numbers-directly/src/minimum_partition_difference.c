#include "minimum_partition_difference.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

static int choose(const int *nums, int left, int plus, int minus, int difference) {
    if (left == 0) return abs(difference);
    int best = INT_MAX;
    if (plus > 0) best = choose(nums + 1, left - 1, plus - 1, minus, difference + *nums);
    if (minus > 0) best = imin(best, choose(nums + 1, left - 1, plus, minus - 1, difference - *nums));
    return best;
}

int minimum_difference(const int *nums, int count) {
    return choose(nums, count, count / 2, count / 2, 0);
}
