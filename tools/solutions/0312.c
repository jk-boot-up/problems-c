//// h
/* A burst balloon pays its number times both neighbours. Returns the most coins from bursting all of them. */
int max_coins(const int *nums, int n);
//// v1
int max_coins(const int *nums, int n) {
    int most = 0;
    int *rest = xmalloc((size_t)n * sizeof *rest);
    for (int i = 0; i < n; i++) { /* burst balloon i first */
        int coins = nums[i] * (i > 0 ? nums[i - 1] : 1) * (i + 1 < n ? nums[i + 1] : 1);
        int left = 0;
        for (int j = 0; j < n; j++) {
            if (j != i) rest[left++] = nums[j];
        }
        most = imax(most, coins + max_coins(rest, left));
    }
    free(rest);
    return most;
}
//// v2
int max_coins(const int *nums, int n) {
    int size = n + 2;
    int *a = xmalloc((size_t)size * sizeof *a); /* nums with a 1 at both ends */
    a[0] = a[size - 1] = 1;
    memcpy(a + 1, nums, (size_t)n * sizeof *a);
    int (*dp)[size] = xcalloc((size_t)size, sizeof *dp); /* dp[l][r] = most coins from the balloons between l and r */
    for (int gap = 2; gap < size; gap++) {
        for (int l = 0; l + gap < size; l++) {
            int r = l + gap;
            for (int k = l + 1; k < r; k++) { /* k bursts last */
                dp[l][r] = imax(dp[l][r], dp[l][k] + a[l] * a[k] * a[r] + dp[k][r]);
            }
        }
    }
    int result = dp[0][size - 1];
    free(dp);
    free(a);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(167, max_coins(INTS(3, 1, 5, 8)));
    CHECK_INT(10, max_coins(INTS(1, 5)));
    CHECK_INT(7, max_coins(INTS(7)));
}
