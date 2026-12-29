//// h
/* One operation adds 1 to a number. Returns the fewest operations to make the array strictly increasing. */
int min_operations(const int *nums, int n);
//// v1
int min_operations(const int *nums, int n) {
    int operations = 0, max = INT_MIN; /* largest nums[i] - i so far */
    for (int i = 0; i < n; i++) {
        max = imax(max, nums[i] - i);
        operations += max + i - nums[i];
    }
    return operations;
}
//// v2
int min_operations(const int *nums, int n) {
    int operations = 0, last = 0;
    for (int i = 0; i < n; i++) {
        last = imax(nums[i], last + 1);
        operations += last - nums[i];
    }
    return operations;
}
//// test
TEST(examples) {
    CHECK_INT(3, min_operations(INTS(1, 1, 1)));
    CHECK_INT(14, min_operations(INTS(1, 5, 2, 4, 1)));
    CHECK_INT(0, min_operations(INTS(8)));
}
