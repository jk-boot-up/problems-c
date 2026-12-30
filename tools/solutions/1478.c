//// h
/*
 * Places k mailboxes along the street with n houses. Returns the smallest possible sum of the distances from each house to
 * its closest mailbox.
 */
int min_distance(const int *houses, int n, int k);
//// v1
/* Returns the smallest sum for these n sorted houses, or INT_MAX if there is no mailbox left. */
static int serve(const int *h, int n, int k) {
    if (n == 0) return 0;
    if (k == 0) return INT_MAX;
    int best = INT_MAX;
    for (int size = 1; size <= n; size++) {
        int sum = serve(h + size, n - size, k - 1), median = h[(size - 1) / 2];
        if (sum == INT_MAX) continue;
        for (int i = 0; i < size; i++) sum += abs(h[i] - median);
        best = imin(best, sum);
    }
    return best;
}

int min_distance(const int *houses, int n, int k) {
    int *h = copy_ints(houses, n);
    sort_ints(h, n);
    int sum = serve(h, n, k);
    free(h);
    return sum;
}
//// v2
int min_distance(const int *houses, int n, int k) {
    int *h = copy_ints(houses, n), (*cost)[n] = xcalloc((size_t)n, sizeof *cost);
    sort_ints(h, n);
    for (int i = n - 2; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) cost[i][j] = h[j] - h[i] + (i + 1 < j ? cost[i + 1][j - 1] : 0);
    }
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int j = 1; j <= n; j++) best[j] = cost[0][j - 1];
    for (int boxes = 2; boxes <= k; boxes++) {
        for (int j = n; j > 0; j--) {
            for (int i = 0; i < j; i++) best[j] = imin(best[j], best[i] + cost[i][j - 1]);
        }
    }
    int result = best[n];
    free(h);
    free(cost);
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(5, min_distance(INTS(1, 4, 8, 10, 20), 3));
    CHECK_INT(9, min_distance(INTS(2, 3, 5, 12, 18), 2));
    CHECK_INT(8, min_distance(INTS(7, 4, 6, 1), 1));
    CHECK_INT(0, min_distance(INTS(3, 6, 14, 10), 4));
}
