#include "swaps_for_increasing.h"

#include "util.h"

/* Returns the fewest swaps from index i on, or more than n; last_a and last_b stand before it. */
static int swaps(const int *a, const int *b, int n, int i, int last_a, int last_b) {
    if (i == n) return 0;
    int best = n + 1;
    if (a[i] > last_a && b[i] > last_b) best = swaps(a, b, n, i + 1, a[i], b[i]);
    if (b[i] > last_a && a[i] > last_b) best = imin(best, 1 + swaps(a, b, n, i + 1, b[i], a[i]));
    return best;
}

int min_swap(const int *nums1, const int *nums2, int n) { return swaps(nums1, nums2, n, 0, -1, -1); }
