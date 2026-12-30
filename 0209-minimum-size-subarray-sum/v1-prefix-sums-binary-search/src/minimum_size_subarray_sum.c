#include "minimum_size_subarray_sum.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_sub_array_len(int target, const int *nums, int n) {
    int *pre = xcalloc((size_t)n + 1, sizeof *pre);
    for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        int lo = i + 1, hi = n;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (pre[mid] - pre[i] >= target) hi = mid; else lo = mid + 1;
        }
        if (pre[lo] - pre[i] >= target) best = imin(best, lo - i);
    }
    free(pre);
    return best == INT_MAX ? 0 : best;
}
