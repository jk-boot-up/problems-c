//// h
/* Returns the largest sum of a non-empty subarray. */
int max_sub_array(const int *nums, int n);
//// v1
int max_sub_array(const int *nums, int n) {
    int best = INT_MIN;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            best = imax(best, sum);
        }
    }
    return best;
}
//// v2
int max_sub_array(const int *nums, int n) {
    int cur = nums[0], best = nums[0];
    for (int i = 1; i < n; i++) {
        cur = imax(nums[i], cur + nums[i]);
        best = imax(best, cur);
    }
    return best;
}
//// test
TEST(classic) {
    CHECK_INT(6, max_sub_array(INTS(-2, 1, -3, 4, -1, 2, 1, -5, 4)));
}

TEST(all_negative) {
    CHECK_INT(-1, max_sub_array(INTS(-3, -1, -2)));
}

TEST(whole_array) {
    CHECK_INT(23, max_sub_array(INTS(5, 4, -1, 7, 8)));
}
