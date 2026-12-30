#include "maximum_or.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long maximum_or(const int *nums, int n, int k) {
    int *suffix = xcalloc((size_t)n + 1, sizeof *suffix), prefix = 0; /* OR of all numbers from and before each index */
    long long best = 0;
    for (int i = n - 1; i >= 0; i--) suffix[i] = suffix[i + 1] | nums[i];
    for (int i = 0; i < n; i++) {
        best = lmax(best, prefix | (long long)nums[i] << k | suffix[i + 1]);
        prefix |= nums[i];
    }
    free(suffix);
    return best;
}
