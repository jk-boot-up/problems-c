#include "minimum_score_difference.h"

#include <limits.h>
#include <stdlib.h>

#include "util.h"

int minimum_difference(const int *nums, int n, int k) {
    int *sorted = copy_ints(nums, n), best = INT_MAX;
    sort_ints(sorted, n);
    for (int i = k - 1; i < n; i++) best = imin(best, sorted[i] - sorted[i - k + 1]);
    free(sorted);
    return best;
}
