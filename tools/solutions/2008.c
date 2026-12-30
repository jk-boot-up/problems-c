//// h
/*
 * A taxi drives from point 1 to point n. Each of the count rides {start, end, tip} earns end - start + tip; only one
 * passenger at a time. Returns the most money that can be earned.
 */
long long max_taxi_earnings(int n, int (*rides)[3], int count);
//// v1
static int by_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

long long max_taxi_earnings(int n, int (*rides)[3], int count) {
    (void)n;
    int (*r)[3] = xmalloc((size_t)count * sizeof *r);
    memcpy(r, rides, (size_t)count * sizeof *r);
    qsort(r, (size_t)count, sizeof *r, by_end);
    long long *best = xcalloc((size_t)count + 1, sizeof *best); /* best[i]: with the first i rides */
    for (int i = 0; i < count; i++) {
        int lo = 0, hi = i; /* search the number of rides that end before this one starts */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (r[mid][1] <= r[i][0]) lo = mid + 1; else hi = mid;
        }
        best[i + 1] = lmax(best[i], best[lo] + r[i][1] - r[i][0] + r[i][2]);
    }
    long long result = best[count];
    free(r);
    free(best);
    return result;
}
//// v2
long long max_taxi_earnings(int n, int (*rides)[3], int count) {
    Vec *ending = xcalloc((size_t)n + 1, sizeof *ending); /* the rides that end at each point */
    for (int i = 0; i < count; i++) vec_push(&ending[rides[i][1]], i);
    long long *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int p = 1; p <= n; p++) {
        best[p] = best[p - 1];
        for (int i = 0; i < ending[p].len; i++) {
            const int *ride = rides[ending[p].data[i]];
            best[p] = lmax(best[p], best[ride[0]] + p - ride[0] + ride[2]);
        }
    }
    long long result = best[n];
    for (int p = 0; p <= n; p++) vec_free(&ending[p]);
    free(ending);
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(7, max_taxi_earnings(5, ROWS(3, {2, 5, 4}, {1, 5, 1})));
    CHECK_INT(20, max_taxi_earnings(20, ROWS(3, {1, 6, 1}, {3, 10, 2}, {10, 12, 3}, {11, 12, 2}, {12, 15, 2}, {13, 18, 1})));
    CHECK_INT(6, max_taxi_earnings(4, ROWS(3, {1, 2, 1}, {2, 4, 2}, {1, 4, 1})));
}
