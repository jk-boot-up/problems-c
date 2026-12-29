//// h
/* Returns the number of contiguous parts with at least three numbers in which all neighbours have the same difference. */
int number_of_arithmetic_slices(const int *nums, int n);
//// v1
int number_of_arithmetic_slices(const int *nums, int n) {
    int count = 0;
    for (int i = 0; i + 2 < n; i++) {
        for (int j = i + 2; j < n && nums[j] - nums[j - 1] == nums[i + 1] - nums[i]; j++) count++;
    }
    return count;
}
//// v2
int number_of_arithmetic_slices(const int *nums, int n) {
    int total = 0, ending_here = 0;
    for (int i = 2; i < n; i++) {
        if (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) total += ++ending_here;
        else ending_here = 0;
    }
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(3, number_of_arithmetic_slices(INTS(1, 2, 3, 4)));
    CHECK_INT(0, number_of_arithmetic_slices(INTS(1)));
    CHECK_INT(2, number_of_arithmetic_slices(INTS(1, 2, 3, 8, 9, 10)));
    CHECK_INT(6, number_of_arithmetic_slices(INTS(1, 3, 5, 7, 9)));
    CHECK_INT(1, number_of_arithmetic_slices(INTS(7, 7, 7)));
}
