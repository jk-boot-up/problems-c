//// h
/*
 * n computers run at the same time; the count batteries can be exchanged at any moment. Returns the most minutes for which
 * all computers can run.
 */
long long max_run_time(int n, const int *batteries, int count);
//// v1
long long max_run_time(int n, const int *batteries, int count) {
    long long lo = 0, hi = 0;
    for (int i = 0; i < count; i++) hi += batteries[i];
    hi /= n;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2, usable = 0;
        for (int i = 0; i < count; i++) usable += lmin(batteries[i], mid);
        if (usable >= n * mid) lo = mid; else hi = mid - 1;
    }
    return lo;
}
//// v2
long long max_run_time(int n, const int *batteries, int count) {
    int *sorted = copy_ints(batteries, count);
    sort_ints(sorted, count);
    long long sum = 0;
    for (int i = 0; i < count; i++) sum += sorted[i];
    for (int i = count - 1; sorted[i] > sum / n; i--) { /* runs one computer all the time */
        sum -= sorted[i];
        n--;
    }
    free(sorted);
    return sum / n;
}
//// test
TEST(examples) {
    CHECK_INT(4, max_run_time(2, INTS(3, 3, 3)));
    CHECK_INT(2, max_run_time(2, INTS(1, 1, 1, 1)));
    CHECK_INT(8, max_run_time(3, INTS(10, 10, 3, 5)));
    CHECK_INT(43, max_run_time(1, INTS(10, 10, 3, 5, 15)));
    CHECK_INT(1000000000, max_run_time(1, INTS(1000000000)));
}
