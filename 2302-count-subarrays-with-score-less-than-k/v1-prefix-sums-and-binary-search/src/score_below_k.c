#include "score_below_k.h"

#include <stdlib.h>

#include "alloc.h"

long long count_subarrays(const int *nums, int n, long long k) {
    long long *prefix = xcalloc((size_t)n + 1, sizeof *prefix), total = 0;
    for (int end = 1; end <= n; end++) {
        prefix[end] = prefix[end - 1] + nums[end - 1];
        int lo = 0, hi = end; /* search the first start with a small enough score */
        while (lo < hi) {
            int start = lo + (hi - lo) / 2;
            if ((prefix[end] - prefix[start]) * (end - start) < k) hi = start; else lo = start + 1;
        }
        total += end - lo;
    }
    free(prefix);
    return total;
}
