#include "kth_smallest_pair_distance.h"

#include <stdlib.h>

#include "util.h"

int smallest_distance_pair(const int *nums, int n, int k) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int lo = 0, hi = sorted[n - 1] - sorted[0];
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2, pairs = 0; /* pairs with at most this distance */
        for (int l = 0, r = 1; r < n; r++) {
            while (sorted[r] - sorted[l] > limit) l++;
            pairs += r - l;
        }
        if (pairs >= k) hi = limit; else lo = limit + 1;
    }
    free(sorted);
    return lo;
}
