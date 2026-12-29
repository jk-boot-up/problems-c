//// h
/* Returns the length of the longest contiguous part in which no two numbers (>= 1) have a common bit. */
int longest_nice_subarray(const int *nums, int n);
//// v1
int longest_nice_subarray(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        int used = 0, j = i;
        while (j < n && (used & nums[j]) == 0) used |= nums[j++];
        best = imax(best, j - i);
    }
    return best;
}
//// v2
int longest_nice_subarray(const int *nums, int n) {
    int used = 0, from = 0, best = 0;
    for (int i = 0; i < n; i++) {
        while ((used & nums[i]) != 0) used ^= nums[from++];
        used |= nums[i];
        best = imax(best, i - from + 1);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, longest_nice_subarray(INTS(1, 3, 8, 48, 10)));
    CHECK_INT(1, longest_nice_subarray(INTS(3, 1, 5, 11, 13)));
    CHECK_INT(4, longest_nice_subarray(INTS(8, 1, 2, 4, 7)));
}
