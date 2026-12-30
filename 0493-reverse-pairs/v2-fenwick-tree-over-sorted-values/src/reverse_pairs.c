#include "reverse_pairs.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns how many of the sorted values are at most x. */
static int count_up_to(const int *sorted, int n, long long x) {
    int lo = 0, hi = n;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (sorted[mid] > x) hi = mid; else lo = mid + 1;
    }
    return lo;
}

static int sum(const int *tree, int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += tree[i];
    return s;
}

int reverse_pairs(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), *tree = xcalloc((size_t)n + 1, sizeof *tree), pairs = 0;
    sort_ints(sorted, n);
    for (int j = 0; j < n; j++) {
        pairs += j - sum(tree, count_up_to(sorted, n, 2LL * nums[j]));
        for (int i = count_up_to(sorted, n, nums[j] - 1LL) + 1; i <= n; i += i & -i) tree[i]++;
    }
    free(sorted);
    free(tree);
    return pairs;
}
