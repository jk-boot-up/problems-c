#include "contains_duplicate_iii.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

/* Index of the first number that is at least x. */
static int lower_bound(const int *a, int n, long long x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff) {
    int *window = xmalloc(((size_t)n + 1) * sizeof *window), size = 0; /* sorted */
    bool found = false;
    for (int i = 0; i < n && !found; i++) {
        long long x = nums[i];
        int near = lower_bound(window, size, x - value_diff);
        found = near < size && window[near] <= x + value_diff;
        int at = lower_bound(window, size, x);
        memmove(window + at + 1, window + at, (size_t)(size++ - at) * sizeof *window);
        window[at] = nums[i];
        if (i < index_diff) continue;
        at = lower_bound(window, size, nums[i - index_diff]);
        memmove(window + at, window + at + 1, (size_t)(--size - at) * sizeof *window);
    }
    free(window);
    return found;
}
