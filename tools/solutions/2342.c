//// h
/* Returns the largest sum of two numbers (> 0) with the same sum of digits, or -1. */
int maximum_sum(const int *nums, int n);
//// v1
int maximum_sum(const int *nums, int n) {
    int *sum = xcalloc((size_t)n, sizeof *sum), best = -1;
    for (int i = 0; i < n; i++) {
        for (int rest = nums[i]; rest > 0; rest /= 10) sum[i] += rest % 10;
        for (int j = 0; j < i; j++) {
            if (sum[i] == sum[j]) best = imax(best, nums[i] + nums[j]);
        }
    }
    free(sum);
    return best;
}
//// v2
int maximum_sum(const int *nums, int n) {
    int largest[82] = {0}, best = -1; /* by the sum of the digits */
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int rest = nums[i]; rest > 0; rest /= 10) sum += rest % 10;
        if (largest[sum] > 0) best = imax(best, largest[sum] + nums[i]);
        largest[sum] = imax(largest[sum], nums[i]);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(54, maximum_sum(INTS(18, 43, 36, 13, 7)));
    CHECK_INT(-1, maximum_sum(INTS(10, 12, 19, 14)));
    CHECK_INT(1999999998, maximum_sum(INTS(999999999, 999999999)));
}
