//// h
/* Returns the length of the longest run of ones in nums, which holds only 0 and 1. */
int find_max_consecutive_ones(const int *nums, int n);
//// v1
int find_max_consecutive_ones(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int end = start;
        while (end < n && nums[end] == 1) end++;
        best = imax(best, end - start);
    }
    return best;
}
//// v2
int find_max_consecutive_ones(const int *nums, int n) {
    int run = 0, best = 0;
    for (int i = 0; i < n; i++) {
        run = nums[i] == 1 ? run + 1 : 0;
        best = imax(best, run);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_max_consecutive_ones(INTS(1, 1, 0, 1, 1, 1)));
    CHECK_INT(2, find_max_consecutive_ones(INTS(1, 0, 1, 1, 0, 1)));
    CHECK_INT(0, find_max_consecutive_ones(INTS(0)));
}
