//// h
/* Returns the length of the longest contiguous part that strictly rises or strictly falls. */
int longest_monotonic_subarray(const int *nums, int n);
//// v1
int longest_monotonic_subarray(const int *nums, int n) {
    int best = 1;
    for (int i = 0; i < n; i++) {
        int up = i + 1, down = i + 1;
        while (up < n && nums[up] > nums[up - 1]) up++;
        while (down < n && nums[down] < nums[down - 1]) down++;
        best = imax(best, imax(up, down) - i);
    }
    return best;
}
//// v2
int longest_monotonic_subarray(const int *nums, int n) {
    int up = 1, down = 1, best = 1;
    for (int i = 1; i < n; i++) {
        up = nums[i] > nums[i - 1] ? up + 1 : 1;
        down = nums[i] < nums[i - 1] ? down + 1 : 1;
        best = imax(best, imax(up, down));
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, longest_monotonic_subarray(INTS(1, 4, 3, 3, 2)));
    CHECK_INT(1, longest_monotonic_subarray(INTS(3, 3, 3, 3)));
    CHECK_INT(3, longest_monotonic_subarray(INTS(3, 2, 1)));
    CHECK_INT(4, longest_monotonic_subarray(INTS(5, 1, 2, 3, 9, 4)));
}
