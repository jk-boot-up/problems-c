#include "minimize_max_pair_difference.h"

#include <stdlib.h>

#include "util.h"

int minimize_max(const int *nums, int n, int p) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int lo = 0, hi = sorted[n - 1] - sorted[0];
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2, pairs = 0;
        for (int i = 1; i < n; i++) {
            if (sorted[i] - sorted[i - 1] > limit) continue;
            pairs++;
            i++; /* both are used */
        }
        if (pairs >= p) hi = limit; else lo = limit + 1;
    }
    free(sorted);
    return lo;
}
