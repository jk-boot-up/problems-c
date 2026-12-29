//// h
/*
 * Returns the number of places to cut the array into two parts, both not empty, so that the sum on the left is not smaller.
 */
int ways_to_split_array(const int *nums, int n);
//// v1
int ways_to_split_array(const int *nums, int n) {
    int ways = 0;
    for (int i = 0; i < n - 1; i++) {
        long long difference = 0;
        for (int j = 0; j < n; j++) difference += j <= i ? nums[j] : -nums[j];
        ways += difference >= 0;
    }
    return ways;
}
//// v2
int ways_to_split_array(const int *nums, int n) {
    long long left = 0, right = 0;
    int ways = 0;
    for (int i = 0; i < n; i++) right += nums[i];
    for (int i = 0; i < n - 1; i++) {
        left += nums[i];
        right -= nums[i];
        ways += left >= right;
    }
    return ways;
}
//// test
TEST(examples) {
    CHECK_INT(2, ways_to_split_array(INTS(10, 4, -8, 7)));
    CHECK_INT(2, ways_to_split_array(INTS(2, 3, 1, 0)));
    CHECK_INT(0, ways_to_split_array(INTS(1, 2)));
}
