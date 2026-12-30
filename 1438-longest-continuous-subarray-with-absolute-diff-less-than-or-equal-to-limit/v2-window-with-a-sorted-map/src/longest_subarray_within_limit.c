#include "longest_subarray_within_limit.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Index of the first number that is at least x. */
static int lower_bound(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (a[mid] < x) lo = mid + 1; else hi = mid;
    }
    return lo;
}

int longest_subarray(const int *nums, int n, int limit) {
    int *window = xmalloc((size_t)n * sizeof *window), size = 0, left = 0, best = 0; /* sorted */
    for (int right = 0; right < n; right++) {
        int at = lower_bound(window, size, nums[right]);
        memmove(window + at + 1, window + at, (size_t)(size++ - at) * sizeof *window);
        window[at] = nums[right];
        while (window[size - 1] - window[0] > limit) {
            at = lower_bound(window, size, nums[left++]);
            memmove(window + at, window + at + 1, (size_t)(--size - at) * sizeof *window);
        }
        best = imax(best, size);
    }
    free(window);
    return best;
}
