#include "min_difference_with_distance.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Returns the index of the first of the sorted values that is at least v. */
static int lower_bound(const int *sorted, int n, int v) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] < v) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int min_absolute_difference(const int *nums, int n, int x) {
    int *allowed = xmalloc((size_t)n * sizeof *allowed), size = 0, best = INT_MAX;
    for (int i = x; i < n; i++) {
        int *at = allowed + lower_bound(allowed, size, nums[i - x]);
        memmove(at + 1, at, (size_t)(allowed + size++ - at) * sizeof *at);
        *at = nums[i - x];
        int above = lower_bound(allowed, size, nums[i]);
        if (above > 0) best = imin(best, nums[i] - allowed[above - 1]);
        if (above < size) best = imin(best, allowed[above] - nums[i]);
    }
    free(allowed);
    return best;
}
