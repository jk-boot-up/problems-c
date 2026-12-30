#include "smallest_or_subarrays.h"

#include <stdlib.h>

#include "alloc.h"

void smallest_subarrays(const int *nums, int n, int *out) {
    int *suffix = xcalloc((size_t)n + 1, sizeof *suffix); /* OR of all numbers from each index on */
    for (int i = n - 1; i >= 0; i--) suffix[i] = suffix[i + 1] | nums[i];
    for (int i = 0; i < n; i++) {
        int or = nums[i], end = i;
        while (or != suffix[i]) or |= nums[++end];
        out[i] = end - i + 1;
    }
    free(suffix);
}
