//// h
/* Returns the largest average of k neighbouring values (1 <= k <= n). */
double find_max_average(const int *nums, int n, int k);
//// v1
double find_max_average(const int *nums, int n, int k) {
    int best = INT_MIN;
    for (int start = 0; start + k <= n; start++) {
        int sum = 0;
        for (int i = start; i < start + k; i++) sum += nums[i];
        best = imax(best, sum);
    }
    return (double)best / k;
}
//// v2
double find_max_average(const int *nums, int n, int k) {
    long long sum = 0;
    for (int i = 0; i < k; i++) sum += nums[i];
    long long best = sum;
    for (int i = k; i < n; i++) {
        sum += nums[i] - nums[i - k];
        best = lmax(best, sum);
    }
    return (double)best / k;
}
//// test
TEST(examples) {
    CHECK_NEAR(12.75, find_max_average(INTS(1, 12, -5, -6, 50, 3), 4));
    CHECK_NEAR(5.0, find_max_average(INTS(5), 1));
}
