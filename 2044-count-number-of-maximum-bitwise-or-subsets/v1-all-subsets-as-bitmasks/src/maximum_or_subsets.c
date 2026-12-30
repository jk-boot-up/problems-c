#include "maximum_or_subsets.h"

#include <stdlib.h>

#include "alloc.h"

int count_max_or_subsets(const int *nums, int n) {
    int all = 1 << n, count = 0, *or = xcalloc((size_t)all, sizeof *or);
    for (int mask = 1; mask < all; mask++) or[mask] = or[mask & (mask - 1)] | nums[__builtin_ctz((unsigned)mask)];
    for (int mask = 0; mask < all; mask++) count += or[mask] == or[all - 1];
    free(or);
    return count;
}
