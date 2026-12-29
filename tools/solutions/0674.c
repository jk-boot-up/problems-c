//// h
/* Returns the length of the longest run of neighbouring numbers in which each is larger than the one before. */
int find_length_of_lcis(const int *nums, int n);
//// v1
int find_length_of_lcis(const int *nums, int n) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int end = start + 1;
        while (end < n && nums[end] > nums[end - 1]) end++;
        best = imax(best, end - start);
    }
    return best;
}
//// v2
int find_length_of_lcis(const int *nums, int n) {
    int run = 1, best = 1;
    for (int i = 1; i < n; i++) {
        run = nums[i] > nums[i - 1] ? run + 1 : 1;
        best = imax(best, run);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, find_length_of_lcis(INTS(1, 3, 5, 4, 7)));
    CHECK_INT(1, find_length_of_lcis(INTS(2, 2, 2, 2, 2)));
}
