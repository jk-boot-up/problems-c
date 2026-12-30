#include "array_from_permutation.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void build_array(int *nums, int n) {
    int *built = xmalloc((size_t)n * sizeof *built);
    for (int i = 0; i < n; i++) built[i] = nums[nums[i]];
    memcpy(nums, built, (size_t)n * sizeof *nums);
    free(built);
}
