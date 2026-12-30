//// h
/*
 * A contiguous part of 1, 2, ..., n is allowed if it does not contain both numbers of any of the p conflicting pairs.
 * Returns the largest number of allowed parts after exactly one pair is removed.
 */
long long max_subarrays(int n, int (*conflicting_pairs)[2], int p);
//// v1
long long max_subarrays(int n, int (*conflicting_pairs)[2], int p) {
    int *limit = xmalloc(((size_t)n + 1) * sizeof *limit); /* a part that ends here must start behind this number */
    long long best = 0;
    for (int removed = 0; removed < p; removed++) {
        memset(limit, 0, ((size_t)n + 1) * sizeof *limit);
        for (int i = 0; i < p; i++) {
            int a = conflicting_pairs[i][0], b = conflicting_pairs[i][1];
            if (i != removed) limit[imax(a, b)] = imax(limit[imax(a, b)], imin(a, b));
        }
        long long count = 0;
        for (int r = 1; r <= n; r++) {
            limit[r] = imax(limit[r], limit[r - 1]);
            count += r - limit[r];
        }
        best = lmax(best, count);
    }
    free(limit);
    return best;
}
//// v2
long long max_subarrays(int n, int (*conflicting_pairs)[2], int p) {
    Vec *partners = xcalloc((size_t)n + 1, sizeof *partners); /* the smaller numbers by the larger one of each pair */
    long long *gain = xcalloc((size_t)n + 1, sizeof *gain), total = 0, best_gain = 0;
    for (int i = 0; i < p; i++) {
        int a = conflicting_pairs[i][0], b = conflicting_pairs[i][1];
        vec_push(&partners[imax(a, b)], imin(a, b));
    }
    int first = 0, second = 0;
    for (int r = 1; r <= n; r++) {
        for (int i = 0; i < partners[r].len; i++) {
            int a = partners[r].data[i];
            if (a > first) {
                second = first;
                first = a;
            } else {
                second = imax(second, a);
            }
        }
        total += r - first;
        gain[first] += first - second;
        best_gain = lmax(best_gain, gain[first]);
    }
    for (int i = 0; i <= n; i++) vec_free(&partners[i]);
    free(partners);
    free(gain);
    return total + best_gain;
}
//// test
TEST(examples) {
    CHECK_INT(9, max_subarrays(4, ROWS(2, {2, 3}, {1, 4})));
    CHECK_INT(12, max_subarrays(5, ROWS(2, {1, 2}, {2, 5}, {3, 5})));
    CHECK_INT(3, max_subarrays(2, ROWS(2, {2, 1})));
}
