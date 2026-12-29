//// h
/* Returns the smallest start value >= 1 to which all numbers can be added in order without the sum falling below 1. */
int min_start_value(const int *nums, int n);
//// v1
int min_start_value(const int *nums, int n) {
    for (int start = 1;; start++) {
        int sum = start;
        bool ok = true;
        for (int i = 0; i < n; i++) {
            sum += nums[i];
            ok &= sum >= 1;
        }
        if (ok) return start;
    }
}
//// v2
int min_start_value(const int *nums, int n) {
    int sum = 0, low = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        low = imin(low, sum);
    }
    return 1 - low;
}
//// test
TEST(examples) {
    CHECK_INT(5, min_start_value(INTS(-3, 2, -3, 4, 2)));
    CHECK_INT(1, min_start_value(INTS(1, 2)));
    CHECK_INT(5, min_start_value(INTS(1, -2, -3)));
}
