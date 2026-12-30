#include "minimum_partition_difference.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns n + 1 lists: list k holds the sums of all choices of k of the n numbers, sorted. */
static Vec *sums(const int *nums, int n) {
    Vec *by_size = xcalloc((size_t)n + 1, sizeof *by_size);
    int *sum = xcalloc((size_t)1 << n, sizeof *sum), *size = xcalloc((size_t)1 << n, sizeof *size); /* of each set of bits */
    vec_push(&by_size[0], 0);
    for (int bit = 0; bit < n; bit++) {
        for (int rest = 0; rest < 1 << bit; rest++) {
            int set = 1 << bit | rest;
            sum[set] = sum[rest] + nums[bit];
            size[set] = size[rest] + 1;
            vec_push(&by_size[size[set]], sum[set]);
        }
    }
    for (int k = 0; k <= n; k++) sort_ints(by_size[k].data, by_size[k].len);
    free(sum);
    free(size);
    return by_size;
}

int minimum_difference(const int *nums, int count) {
    int n = count / 2, total = 0, best = INT_MAX;
    for (int i = 0; i < count; i++) total += nums[i];
    Vec *left = sums(nums, n), *right = sums(nums + n, n);
    for (int k = 0; k <= n; k++) {
        const Vec *a = &left[k], *b = &right[n - k];
        for (int i = 0, j = b->len - 1; i < a->len && j >= 0;) {
            int difference = 2 * (a->data[i] + b->data[j]) - total;
            best = imin(best, abs(difference));
            if (difference < 0) i++; else j--;
        }
    }
    for (int k = 0; k <= n; k++) {
        vec_free(&left[k]);
        vec_free(&right[k]);
    }
    free(left);
    free(right);
    return best;
}
