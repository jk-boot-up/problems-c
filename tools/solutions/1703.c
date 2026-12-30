//// h
/*
 * nums consists of 0 and at least k times 1. A move swaps two neighbours. Returns the fewest moves after which k ones stand
 * side by side.
 */
int min_moves(const int *nums, int n, int k);
//// v1
int min_moves(const int *nums, int n, int k) {
    Vec at = {0}; /* indices of the ones */
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        if (nums[i] == 1) vec_push(&at, i);
    }
    for (int i = 0; i + k <= at.len; i++) {
        int mid = i + k / 2, cost = 0;
        for (int j = i; j < i + k; j++) cost += abs(at.data[j] - at.data[mid]) - abs(j - mid);
        best = imin(best, cost);
    }
    vec_free(&at);
    return best;
}
//// v2
int min_moves(const int *nums, int n, int k) {
    Vec q = {0}; /* index of each one minus the number of ones before it */
    for (int i = 0; i < n; i++) {
        if (nums[i] == 1) vec_push(&q, i - q.len);
    }
    long long *sum = xcalloc((size_t)q.len + 1, sizeof *sum), best = LLONG_MAX; /* prefix sums */
    for (int i = 0; i < q.len; i++) sum[i + 1] = sum[i] + q.data[i];
    int left = k / 2, right = k - 1 - left; /* how many ones stand on both sides of the middle one */
    for (int i = 0; i + k <= q.len; i++) {
        int mid = i + left;
        long long cost = (sum[i + k] - sum[mid + 1]) - (sum[mid] - sum[i]) + (long long)(left - right) * q.data[mid];
        best = lmin(best, cost);
    }
    vec_free(&q);
    free(sum);
    return (int)best;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_moves(INTS(1, 0, 0, 1, 0, 1), 2));
    CHECK_INT(5, min_moves(INTS(1, 0, 0, 0, 0, 0, 1, 1), 3));
    CHECK_INT(0, min_moves(INTS(1, 1, 0, 1), 2));
    CHECK_INT(0, min_moves(INTS(0, 1), 1));
    CHECK_INT(4, min_moves(INTS(1, 0, 1, 0, 1, 0, 1), 4));
}
