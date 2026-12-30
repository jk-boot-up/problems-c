#include "ordered_triplet_value.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long maximum_triplet_value(const int *nums, int n) {
    int *after = xcalloc((size_t)n + 1, sizeof *after), before = nums[0]; /* after[i]: largest number from i on */
    for (int i = n - 1; i >= 0; i--) after[i] = imax(after[i + 1], nums[i]);
    long long best = 0;
    for (int j = 1; j < n - 1; j++) {
        best = lmax(best, (long long)(before - nums[j]) * after[j + 1]);
        before = imax(before, nums[j]);
    }
    free(after);
    return best;
}
