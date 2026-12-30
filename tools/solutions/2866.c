//// h
/*
 * Tower i may be at most max_heights[i] high; the heights must rise (or stay) up to some peak and then fall (or stay).
 * Returns the largest sum of heights.
 */
long long maximum_sum_of_heights(const int *max_heights, int n);
//// v1
long long maximum_sum_of_heights(const int *max_heights, int n) {
    long long best = 0;
    for (int peak = 0; peak < n; peak++) {
        long long sum = max_heights[peak];
        for (int i = peak - 1, h = max_heights[peak]; i >= 0; i--) sum += h = imin(h, max_heights[i]);
        for (int i = peak + 1, h = max_heights[peak]; i < n; i++) sum += h = imin(h, max_heights[i]);
        best = lmax(best, sum);
    }
    return best;
}
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(13, maximum_sum_of_heights(INTS(5, 3, 4, 1, 1)));
    CHECK_INT(22, maximum_sum_of_heights(INTS(6, 5, 3, 9, 2, 7)));
    CHECK_INT(18, maximum_sum_of_heights(INTS(3, 2, 5, 5, 2, 3)));
    CHECK_INT(3000000000, maximum_sum_of_heights(INTS(1000000000, 1000000000, 1000000000)));
}
