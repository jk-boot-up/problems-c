//// h
/* Returns the largest absolute value of the sum of a contiguous part, which can be empty. */
int max_absolute_sum(const int *nums, int n);
//// v1
int max_absolute_sum(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            best = imax(best, abs(sum));
        }
    }
    return best;
}
//// v2
int max_absolute_sum(const int *nums, int n) {
    int high = 0, low = 0, best = 0; /* largest and smallest sum of a part that ends here */
    for (int i = 0; i < n; i++) {
        high = imax(0, high + nums[i]);
        low = imin(0, low + nums[i]);
        best = imax(best, imax(high, -low));
    }
    return best;
}
//// v3
int max_absolute_sum(const int *nums, int n) {
    int prefix = 0, min = 0, max = 0;
    for (int i = 0; i < n; i++) {
        prefix += nums[i];
        min = imin(min, prefix);
        max = imax(max, prefix);
    }
    return max - min;
}
//// test
TEST(examples) {
    CHECK_INT(5, max_absolute_sum(INTS(1, -3, 2, 3, -4)));
    CHECK_INT(8, max_absolute_sum(INTS(2, -5, 1, -4, 3, -2)));
    CHECK_INT(0, max_absolute_sum(INTS(0)));
    CHECK_INT(3, max_absolute_sum(INTS(-1, -2)));
}
