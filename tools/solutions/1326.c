//// h
/*
 * The garden goes from 0 to n; tap i (0 to n) waters everything from i - ranges[i] to i + ranges[i]. Returns the fewest taps
 * that water the whole garden, or -1.
 */
int min_taps(int n, const int *ranges);
//// v1
int min_taps(int n, const int *ranges) {
    int *dp = xmalloc(((size_t)n + 1) * sizeof *dp); /* fewest taps for the garden up to each place */
    for (int i = 0; i <= n; i++) dp[i] = i == 0 ? 0 : n + 2;
    for (int i = 0; i <= n; i++) {
        int l = imax(0, i - ranges[i]), r = imin(n, i + ranges[i]);
        for (int x = l + 1; x <= r; x++) dp[x] = imin(dp[x], dp[l] + 1);
    }
    int taps = dp[n];
    free(dp);
    return taps > n + 1 ? -1 : taps;
}
//// v2
int min_taps(int n, const int *ranges) {
    int *reach = xcalloc((size_t)n + 1, sizeof *reach); /* the farthest right end by the left end */
    for (int i = 0; i <= n; i++) {
        int l = imax(0, i - ranges[i]);
        reach[l] = imax(reach[l], imin(n, i + ranges[i]));
    }
    int taps = 0, end = 0, farthest = 0;
    for (int i = 0; i < n && taps >= 0; i++) {
        farthest = imax(farthest, reach[i]);
        if (i < end) continue;
        taps = farthest > i ? taps + 1 : -1;
        end = farthest;
    }
    free(reach);
    return taps;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_taps(5, (const int[]){3, 4, 1, 1, 0, 0}));
    CHECK_INT(-1, min_taps(3, (const int[]){0, 0, 0, 0}));
    CHECK_INT(3, min_taps(7, (const int[]){1, 2, 1, 0, 2, 1, 0, 1}));
    CHECK_INT(2, min_taps(8, (const int[]){4, 0, 0, 0, 0, 0, 0, 0, 4}));
}
