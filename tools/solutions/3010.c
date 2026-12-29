//// h
/* Cuts the n >= 3 numbers into three parts; each costs its first number. Returns the lowest total cost. */
int minimum_cost(const int *nums, int n);
//// v1
int minimum_cost(const int *nums, int n) {
    int best = INT_MAX;
    for (int i = 1; i < n; i++) {
        for (int j = i + 1; j < n; j++) best = imin(best, nums[0] + nums[i] + nums[j]);
    }
    return best;
}
//// v2
int minimum_cost(const int *nums, int n) {
    int first = INT_MAX, second = INT_MAX;
    for (int i = 1; i < n; i++) {
        if (nums[i] < first) {
            second = first;
            first = nums[i];
        } else {
            second = imin(second, nums[i]);
        }
    }
    return nums[0] + first + second;
}
//// test
TEST(examples) {
    CHECK_INT(6, minimum_cost(INTS(1, 2, 3, 12)));
    CHECK_INT(12, minimum_cost(INTS(5, 4, 3)));
    CHECK_INT(12, minimum_cost(INTS(10, 3, 1, 1)));
}
