#include "min_sum_squared_difference.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long min_sum_square_diff(const int *nums1, const int *nums2, int n, int k1, int k2) {
    int *d = xmalloc((size_t)n * sizeof *d), i = n - 1; /* the differences from i on are lowered to height */
    for (int k = 0; k < n; k++) d[k] = abs(nums1[k] - nums2[k]);
    sort_ints(d, n);
    long long steps = (long long)k1 + k2, sum = 0, height = d[i];
    while (height > 0) {
        while (i > 0 && d[i - 1] >= height) i--;
        long long width = n - i, next = i > 0 ? d[i - 1] : 0, cost = width * (height - next);
        if (cost > steps) { /* not enough for the whole level */
            height -= steps / width;
            long long lower = steps % width;
            sum = lower * (height - 1) * (height - 1) + (width - lower) * height * height;
            break;
        }
        steps -= cost;
        height = next;
    }
    for (int j = 0; j < i && height > 0; j++) sum += (long long)d[j] * d[j];
    free(d);
    return sum;
}
