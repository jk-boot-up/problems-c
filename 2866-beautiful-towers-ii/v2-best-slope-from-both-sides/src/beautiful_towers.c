#include "beautiful_towers.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns for each index the largest sum of heights that rise up to it. The caller frees the result. */
static long long *slopes(const int *h, int n) {
    long long *sum = xmalloc((size_t)n * sizeof *sum);
    Vec stack = {0};
    for (int i = 0; i < n; i++) {
        while (stack.len > 0 && h[vec_top(&stack)] >= h[i]) vec_pop(&stack);
        int lower = stack.len == 0 ? -1 : vec_top(&stack);
        sum[i] = (long long)(i - lower) * h[i] + (lower < 0 ? 0 : sum[lower]);
        vec_push(&stack, i);
    }
    vec_free(&stack);
    return sum;
}

long long maximum_sum_of_heights(const int *max_heights, int n) {
    int *reversed = xmalloc((size_t)n * sizeof *reversed);
    for (int i = 0; i < n; i++) reversed[i] = max_heights[n - 1 - i];
    long long *left = slopes(max_heights, n), *right = slopes(reversed, n), best = 0;
    for (int i = 0; i < n; i++) best = lmax(best, left[i] + right[n - 1 - i] - max_heights[i]);
    free(reversed);
    free(left);
    free(right);
    return best;
}
