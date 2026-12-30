//// h
/* Forms p pairs of different indices. Returns the smallest possible value of the largest difference within a pair. */
int minimize_max(const int *nums, int n, int p);
//// v1
int minimize_max(const int *nums, int n, int p) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    size_t size = ((size_t)p + 1) * sizeof(int);
    int *before = xmalloc(size), *last = xmalloc(size), *now = xmalloc(size); /* rows for i - 2, i - 1 and i numbers */
    for (int j = 0; j <= p; j++) before[j] = last[j] = now[j] = j == 0 ? 0 : INT_MAX;
    for (int i = 1; i < n; i++) {
        for (int j = 1; j <= p; j++) now[j] = imin(last[j], imax(sorted[i] - sorted[i - 1], before[j - 1]));
        int *t = before;
        before = last;
        last = now;
        now = t;
    }
    int result = last[p];
    free(sorted);
    free(before);
    free(last);
    free(now);
    return result;
}
//// v2
int minimize_max(const int *nums, int n, int p) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int lo = 0, hi = sorted[n - 1] - sorted[0];
    while (lo < hi) {
        int limit = lo + (hi - lo) / 2, pairs = 0;
        for (int i = 1; i < n; i++) {
            if (sorted[i] - sorted[i - 1] > limit) continue;
            pairs++;
            i++; /* both are used */
        }
        if (pairs >= p) hi = limit; else lo = limit + 1;
    }
    free(sorted);
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(1, minimize_max(INTS(10, 1, 2, 7, 1, 3), 2));
    CHECK_INT(0, minimize_max(INTS(4, 2, 1, 2), 1));
    CHECK_INT(0, minimize_max(INTS(1, 5), 0));
    CHECK_INT(3, minimize_max(INTS(10, 1, 2, 7, 1, 3), 3));
}
