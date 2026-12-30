#include "sliding_window_median.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

/* Returns the index of the first of the sorted values that is at least x. */
static int lower_bound(const int *sorted, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

void median_sliding_window(const int *nums, int n, int k, double *medians) {
    int *window = xmalloc((size_t)k * sizeof *window), size = 0;
    for (int i = 0; i < n; i++) {
        if (i >= k) {
            int *old = window + lower_bound(window, size, nums[i - k]);
            memmove(old, old + 1, (size_t)(window + --size - old) * sizeof *old);
        }
        int *at = window + lower_bound(window, size, nums[i]);
        memmove(at + 1, at, (size_t)(window + size++ - at) * sizeof *at);
        *at = nums[i];
        if (i >= k - 1) medians[i - k + 1] = ((double)window[(k - 1) / 2] + window[k / 2]) / 2;
    }
    free(window);
}
