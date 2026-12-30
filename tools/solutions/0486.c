//// h
/*
 * Two players take turns and remove a number from one of the two ends. Returns whether the first one can get at least as much
 * as the second one.
 */
bool predict_the_winner(const int *nums, int n);
//// v1
/* Returns by how much the player whose turn it is can win with these n numbers. */
static int lead(const int *nums, int n) {
    if (n == 1) return nums[0];
    return imax(nums[0] - lead(nums + 1, n - 1), nums[n - 1] - lead(nums, n - 1));
}

bool predict_the_winner(const int *nums, int n) {
    return lead(nums, n) >= 0;
}
//// v2
bool predict_the_winner(const int *nums, int n) {
    int *lead = xmalloc((size_t)n * sizeof *lead); /* lead[j]: best difference for the numbers i to j */
    for (int i = n - 1; i >= 0; i--) {
        lead[i] = nums[i];
        for (int j = i + 1; j < n; j++) lead[j] = imax(nums[i] - lead[j], nums[j] - lead[j - 1]);
    }
    bool wins = lead[n - 1] >= 0;
    free(lead);
    return wins;
}
//// test
TEST(examples) {
    CHECK(!predict_the_winner(INTS(1, 5, 2)));
    CHECK(predict_the_winner(INTS(1, 5, 233, 7)));
    CHECK(predict_the_winner(INTS(0)));
    CHECK(predict_the_winner(INTS(2, 2)));
}
