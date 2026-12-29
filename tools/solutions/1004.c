//// h
/* Returns the length of the longest run of ones after changing at most k zeros. */
int longest_ones(const int *nums, int n, int k);
//// v1
int longest_ones(const int *nums, int n, int k) {
    int best = 0;
    for (int start = 0; start < n; start++) {
        int zeros = 0, end = start;
        while (end < n && zeros + 1 - nums[end] <= k) zeros += 1 - nums[end++];
        best = imax(best, end - start);
    }
    return best;
}
//// v2
int longest_ones(const int *nums, int n, int k) {
    int left = 0, zeros = 0, best = 0;
    for (int right = 0; right < n; right++) {
        if (nums[right] == 0) zeros++;
        while (zeros > k) {
            if (nums[left++] == 0) zeros--;
        }
        best = imax(best, right - left + 1);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(6, longest_ones(INTS(1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0), 2));
    CHECK_INT(10, longest_ones(INTS(0, 0, 1, 1, 0, 0, 1, 1, 1, 0, 1, 1, 0, 0, 0, 1, 1, 1, 1), 3));
    CHECK_INT(0, longest_ones(INTS(0, 0), 0));
}
