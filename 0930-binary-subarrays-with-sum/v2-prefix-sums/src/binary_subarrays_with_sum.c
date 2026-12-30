#include "binary_subarrays_with_sum.h"

#include <stdlib.h>

#include "alloc.h"

int num_subarrays_with_sum(const int *nums, int n, int goal) {
    int *seen = xcalloc((size_t)n + 1, sizeof *seen), sum = 0, count = 0; /* beginnings per sum */
    seen[0] = 1;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        if (sum >= goal) count += seen[sum - goal];
        seen[sum]++;
    }
    free(seen);
    return count;
}
