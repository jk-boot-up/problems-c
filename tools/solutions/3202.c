//// h
/* Returns the length of the longest subsequence in which all sums of two neighbours have the same remainder modulo k. */
int maximum_length(const int *nums, int n, int k);
//// v1
int maximum_length(const int *nums, int n, int k) {
    int (*length)[k] = xcalloc((size_t)k, sizeof *length), longest = 0; /* by the last two remainders */
    for (int i = 0; i < n; i++) {
        int x = nums[i] % k;
        for (int a = 0; a < k; a++) {
            length[a][x] = length[x][a] + 1;
            longest = imax(longest, length[a][x]);
        }
    }
    free(length);
    return longest;
}
//// v2
int maximum_length(const int *nums, int n, int k) {
    int *best = xmalloc((size_t)k * sizeof *best), longest = 0; /* longest subsequence by its last remainder */
    for (int r = 0; r < k; r++) {
        memset(best, 0, (size_t)k * sizeof *best);
        for (int i = 0; i < n; i++) {
            int x = nums[i] % k;
            best[x] = best[(r - x + k) % k] + 1;
            longest = imax(longest, best[x]);
        }
    }
    free(best);
    return longest;
}
//// test
TEST(examples) {
    CHECK_INT(5, maximum_length(INTS(1, 2, 3, 4, 5), 2));
    CHECK_INT(4, maximum_length(INTS(1, 4, 2, 3, 1, 4), 3));
    CHECK_INT(3, maximum_length(INTS(7, 9, 2), 1));
    CHECK_INT(2, maximum_length(INTS(1, 2), 10));
}
