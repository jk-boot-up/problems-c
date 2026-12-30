#include "partition_equal_subset_sum.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

bool can_partition(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += nums[i];
    if (total % 2 == 1) return false;
    int target = total / 2;
    bool *can = xcalloc((size_t)target + 1, sizeof *can); /* can[s]: some values add up to s */
    can[0] = true;
    for (int i = 0; i < n; i++) {
        for (int s = target; s >= nums[i]; s--) can[s] |= can[s - nums[i]];
    }
    bool result = can[target];
    free(can);
    return result;
}
