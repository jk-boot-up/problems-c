//// h
/*
 * Cuts the array of positive numbers into at most k contiguous parts, none empty. Returns the largest possible sum of their
 * averages.
 */
double largest_sum_of_averages(const int *nums, int n, int k);
//// v1
double largest_sum_of_averages(const int *nums, int n, int k) {
    if (n == 0) return 0;
    if (k == 0) return -1e18; /* not possible */
    double best = 0, sum = 0;
    for (int size = 1; size <= n; size++) {
        sum += nums[size - 1];
        double all = sum / size + largest_sum_of_averages(nums + size, n - size, k - 1);
        if (all > best) best = all;
    }
    return best;
}
//// v2
double largest_sum_of_averages(const int *nums, int n, int k) {
    int *prefix = xcalloc((size_t)n + 1, sizeof *prefix);
    double *best = xcalloc((size_t)n + 1, sizeof *best); /* for the first numbers with the parts so far */
    for (int i = 1; i <= n; i++) {
        prefix[i] = prefix[i - 1] + nums[i - 1];
        best[i] = (double)prefix[i] / i;
    }
    for (int parts = 2; parts <= k; parts++) {
        for (int i = n; i >= parts; i--) {
            for (int j = parts - 1; j < i; j++) {
                double all = best[j] + (double)(prefix[i] - prefix[j]) / (i - j);
                if (all > best[i]) best[i] = all;
            }
        }
    }
    double result = best[n];
    free(prefix);
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_NEAR(20.0, largest_sum_of_averages(INTS(9, 1, 2, 3, 9), 3));
    CHECK_NEAR(20.5, largest_sum_of_averages(INTS(1, 2, 3, 4, 5, 6, 7), 4));
    CHECK_NEAR(4.0, largest_sum_of_averages(INTS(4), 1));
}
