//// h
/* Returns the length of the longest subsequence with equal differences. There are n >= 2 numbers from 0 to 500. */
int longest_arith_seq_length(const int *nums, int n);
//// v1
int longest_arith_seq_length(const int *nums, int n) {
    int best = 2;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int d = nums[j] - nums[i], expected = nums[j] + d, length = 2;
            for (int k = j + 1; k < n; k++) {
                if (nums[k] != expected) continue;
                expected += d;
                length++;
            }
            best = imax(best, length);
        }
    }
    return best;
}
//// v2
int longest_arith_seq_length(const int *nums, int n) {
    int (*steps)[1001] = xcalloc((size_t)n, sizeof *steps), best = 0; /* steps[i][d + 500]: length minus 1 */
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            int d = nums[i] - nums[j] + 500;
            steps[i][d] = imax(steps[i][d], steps[j][d] + 1);
            best = imax(best, steps[i][d]);
        }
    }
    free(steps);
    return best + 1;
}
//// test
TEST(examples) {
    CHECK_INT(4, longest_arith_seq_length(INTS(3, 6, 9, 12)));
    CHECK_INT(3, longest_arith_seq_length(INTS(9, 4, 7, 2, 10)));
    CHECK_INT(4, longest_arith_seq_length(INTS(20, 1, 15, 3, 10, 5, 8)));
    CHECK_INT(3, longest_arith_seq_length(INTS(5, 5, 5)));
}
