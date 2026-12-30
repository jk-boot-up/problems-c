//// h
/*
 * Each of the n events is {first day, last day, value}. Attends at most k events, never two on the same day. Returns the
 * largest sum of their values.
 */
int max_value(int (*events)[3], int n, int k);
//// v1
static int best(int (*events)[3], int n, int busy_until, int k) {
    if (n == 0 || k == 0) return 0;
    int skip = best(events + 1, n - 1, busy_until, k);
    if (events[0][0] <= busy_until) return skip;
    return imax(skip, events[0][2] + best(events + 1, n - 1, events[0][1], k - 1));
}

int max_value(int (*events)[3], int n, int k) {
    int (*sorted)[3] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, events, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_first);
    int result = best(sorted, n, 0, k);
    free(sorted);
    return result;
}
//// v2
static int by_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int max_value(int (*events)[3], int n, int k) {
    int (*sorted)[3] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, events, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_end);
    int *earlier = xmalloc((size_t)n * sizeof *earlier); /* number of events that end before each one starts */
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = i;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (sorted[mid][1] < sorted[i][0]) lo = mid + 1; else hi = mid;
        }
        earlier[i] = lo;
    }
    int *row = xcalloc((size_t)n + 1, sizeof *row), *next = xcalloc((size_t)n + 1, sizeof *next); /* for the first i events */
    for (int j = 1; j <= k; j++) {
        for (int i = 0; i < n; i++) next[i + 1] = imax(next[i], sorted[i][2] + row[earlier[i]]);
        int *t = row;
        row = next;
        next = t;
    }
    int result = row[n];
    free(sorted);
    free(earlier);
    free(row);
    free(next);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(7, max_value(ROWS(3, {1, 2, 4}, {3, 4, 3}, {2, 3, 1}), 2));
    CHECK_INT(10, max_value(ROWS(3, {1, 2, 4}, {3, 4, 3}, {2, 3, 10}), 2));
    CHECK_INT(9, max_value(ROWS(3, {1, 1, 1}, {2, 2, 2}, {3, 3, 3}, {4, 4, 4}), 3));
    CHECK_INT(5, max_value(ROWS(3, {1, 3, 5}, {3, 5, 4}), 2));
}
