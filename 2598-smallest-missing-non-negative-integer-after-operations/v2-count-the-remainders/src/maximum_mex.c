#include "maximum_mex.h"

#include <stdlib.h>

#include "alloc.h"

int find_smallest_integer(const int *nums, int n, int value) {
    int *supply = xcalloc((size_t)value, sizeof *supply), mex = 0;
    for (int i = 0; i < n; i++) supply[(nums[i] % value + value) % value]++;
    while (supply[mex % value]-- > 0) mex++;
    free(supply);
    return mex;
}
