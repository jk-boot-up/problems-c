#include "count_fair_pairs.h"

#include <stdlib.h>

#include "util.h"

/* Returns the number of pairs with at most this sum. */
static long long count_up_to(const int *sorted, int n, long long limit) {
    long long pairs = 0;
    for (int l = 0, r = n - 1; l < r;) {
        if ((long long)sorted[l] + sorted[r] <= limit) pairs += r - l++;
        else r--;
    }
    return pairs;
}

long long count_fair_pairs(const int *nums, int n, int lower, int upper) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    long long pairs = count_up_to(sorted, n, upper) - count_up_to(sorted, n, lower - 1LL);
    free(sorted);
    return pairs;
}
