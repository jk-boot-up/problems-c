#include "most_frequent_after_increments.h"

#include <stdlib.h>

#include "util.h"

int max_frequency(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n), lo = 0, best = 0;
    long long sum = 0;
    sort_ints(a, n);
    for (int hi = 0; hi < n; hi++) {
        sum += a[hi];
        while ((long long)a[hi] * (hi - lo + 1) - sum > k) sum -= a[lo++];
        best = imax(best, hi - lo + 1);
    }
    free(a);
    return best;
}
