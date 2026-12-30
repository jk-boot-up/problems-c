#include "consecutive_ones.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

int min_moves(const int *nums, int n, int k) {
    Vec q = {0}; /* index of each one minus the number of ones before it */
    for (int i = 0; i < n; i++) {
        if (nums[i] == 1) vec_push(&q, i - q.len);
    }
    long long *sum = xcalloc((size_t)q.len + 1, sizeof *sum), best = LLONG_MAX; /* prefix sums */
    for (int i = 0; i < q.len; i++) sum[i + 1] = sum[i] + q.data[i];
    int left = k / 2, right = k - 1 - left; /* how many ones stand on both sides of the middle one */
    for (int i = 0; i + k <= q.len; i++) {
        int mid = i + left;
        long long cost = (sum[i + k] - sum[mid + 1]) - (sum[mid] - sum[i]) + (long long)(left - right) * q.data[mid];
        best = lmin(best, cost);
    }
    vec_free(&q);
    free(sum);
    return (int)best;
}
