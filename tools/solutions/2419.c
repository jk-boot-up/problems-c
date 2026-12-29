//// h
/* Returns the length of the longest contiguous part whose bitwise AND is the largest possible one. */
int longest_subarray(const int *nums, int n);
//// v1
int longest_subarray(const int *nums, int n) {
    int max = 0, best = 0;
    for (int i = 0; i < n; i++) {
        int all = nums[i];
        for (int j = i; j < n; j++) {
            all &= nums[j];
            if (all > max) {
                max = all;
                best = 0;
            }
            if (all == max) best = imax(best, j - i + 1);
        }
    }
    return best;
}
//// v2
int longest_subarray(const int *nums, int n) {
    int max = 0, run = 0, best = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] > max) {
            max = nums[i];
            run = best = 0;
        }
        run = nums[i] == max ? run + 1 : 0;
        best = imax(best, run);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, longest_subarray(INTS(1, 2, 3, 3, 2, 2)));
    CHECK_INT(1, longest_subarray(INTS(1, 2, 3, 4)));
    CHECK_INT(3, longest_subarray(INTS(5, 5, 1, 5, 5, 5)));
    CHECK_INT(1, longest_subarray(INTS(2, 2, 2, 3)));
}
