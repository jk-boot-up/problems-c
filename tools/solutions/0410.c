//// h
/* Cuts the numbers >= 0 into k contiguous parts so that their largest sum is as small as possible, and returns this sum. */
int split_array(const int *nums, int n, int k);
//// v1
int split_array(const int *nums, int n, int k) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix);
    for (int i = 0; i < n; i++) prefix[i + 1] = prefix[i] + nums[i];
    int (*best)[n + 1] = xmalloc(((size_t)k + 1) * sizeof *best); /* best[j][i]: the first i numbers in j parts */
    for (int j = 0; j <= k; j++) {
        for (int i = 0; i <= n; i++) best[j][i] = INT_MAX; /* not possible */
    }
    best[0][0] = 0;
    for (int j = 1; j <= k; j++) {
        for (int i = 1; i <= n; i++) {
            for (int p = j - 1; p < i; p++) best[j][i] = imin(best[j][i], imax(best[j - 1][p], prefix[i] - prefix[p]));
        }
    }
    int result = best[k][n];
    free(prefix);
    free(best);
    return result;
}
//// v2
/* Number of parts needed if no sum may exceed cap. */
static int pieces(const int *nums, int n, int cap) {
    int count = 1, sum = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] > cap - sum) {
            count++;
            sum = 0;
        }
        sum += nums[i];
    }
    return count;
}

int split_array(const int *nums, int n, int k) {
    int lo = 0, hi = 0;
    for (int i = 0; i < n; i++) {
        lo = imax(lo, nums[i]);
        hi += nums[i];
    }
    while (lo < hi) {
        int cap = lo + (hi - lo) / 2;
        if (pieces(nums, n, cap) <= k) hi = cap; else lo = cap + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(18, split_array(INTS(7, 2, 5, 10, 8), 2));
    CHECK_INT(9, split_array(INTS(1, 2, 3, 4, 5), 2));
    CHECK_INT(4, split_array(INTS(1, 4, 4), 3));
    CHECK_INT(0, split_array(INTS(0), 1));
    CHECK_INT(32, split_array(INTS(7, 2, 5, 10, 8), 1));
    CHECK_INT(10, split_array(INTS(7, 2, 5, 10, 8), 5));
}
