#include "zero_array_two.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static bool enough(const int *nums, int n, int (*queries)[3], int k) {
    long long *change = xcalloc((size_t)n + 1, sizeof *change), active = 0;
    for (int i = 0; i < k; i++) {
        change[queries[i][0]] += queries[i][2];
        change[queries[i][1] + 1] -= queries[i][2];
    }
    bool possible = true;
    for (int i = 0; i < n && possible; i++) possible = (active += change[i]) >= nums[i];
    free(change);
    return possible;
}

int min_zero_array(const int *nums, int n, int (*queries)[3], int q) {
    int lo = 0, hi = q;
    if (!enough(nums, n, queries, hi)) return -1;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (enough(nums, n, queries, mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
