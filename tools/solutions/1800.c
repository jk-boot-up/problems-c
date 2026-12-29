//// h
/* Returns the largest sum of a contiguous part that strictly rises. All numbers are positive. */
int max_ascending_sum(const int *nums, int n);
//// v1
int max_ascending_sum(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int sum = nums[i];
        for (int j = i + 1; j < n && nums[j] > nums[j - 1]; j++) sum += nums[j];
        best = imax(best, sum);
    }
    return best;
}
//// v2
int max_ascending_sum(const int *nums, int n) {
    int sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        sum = i > 0 && nums[i] > nums[i - 1] ? sum + nums[i] : nums[i];
        best = imax(best, sum);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(65, max_ascending_sum(INTS(10, 20, 30, 5, 10, 50)));
    CHECK_INT(150, max_ascending_sum(INTS(10, 20, 30, 40, 50)));
    CHECK_INT(33, max_ascending_sum(INTS(12, 17, 15, 13, 10, 11, 12)));
    CHECK_INT(3, max_ascending_sum(INTS(3, 3, 3)));
}
