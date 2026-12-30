//// h
/* Returns the length of the longest run of ones after deleting exactly one value. */
int longest_subarray(const int *nums, int n);
//// v1
int longest_subarray(const int *nums, int n) {
    int best = 0;
    int *before = xcalloc((size_t)n + 1, sizeof *before); /* before[i] = ones that end just before i */
    int *behind = xcalloc((size_t)n + 1, sizeof *behind); /* behind[i] = ones that begin at i */
    for (int i = 0; i < n; i++) before[i + 1] = nums[i] == 1 ? before[i] + 1 : 0;
    for (int i = n - 1; i >= 0; i--) behind[i] = nums[i] == 1 ? behind[i + 1] + 1 : 0;
    for (int i = 0; i < n; i++) best = imax(best, before[i] + behind[i + 1]);
    free(before);
    free(behind);
    return best;
}
//// v2
int longest_subarray(const int *nums, int n) {
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < n; right++) {
        if (nums[right] == 0) zeros++;
        while (zeros > 1) {
            if (nums[left++] == 0) zeros--;
        }
        best = imax(best, right - left); /* one less than the window, for the deleted value */
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, longest_subarray(INTS(1, 1, 0, 1)));
    CHECK_INT(5, longest_subarray(INTS(0, 1, 1, 1, 0, 1, 1, 0, 1)));
    CHECK_INT(2, longest_subarray(INTS(1, 1, 1)));
}
