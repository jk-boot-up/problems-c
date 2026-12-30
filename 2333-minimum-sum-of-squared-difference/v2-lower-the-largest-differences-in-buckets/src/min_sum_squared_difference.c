#include "min_sum_squared_difference.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

enum { MAX = 100000 };

long long min_sum_square_diff(const int *nums1, const int *nums2, int n, int k1, int k2) {
    long long steps = (long long)k1 + k2, sum = 0;
    long long *count = xcalloc(MAX + 1, sizeof *count); /* number of pairs with each difference */
    for (int i = 0; i < n; i++) count[abs(nums1[i] - nums2[i])]++;
    for (long long d = MAX; d > 0; d--) {
        long long lowered = lmin(steps, count[d]);
        steps -= lowered;
        count[d - 1] += lowered;
        sum += (count[d] - lowered) * d * d;
    }
    free(count);
    return sum;
}
