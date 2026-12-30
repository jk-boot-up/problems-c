//// h
/*
 * One move replaces a number by any from 1 to limit. Returns the fewest moves after which nums[i] + nums[n - 1 - i] is the
 * same for all i; n is even.
 */
int min_moves(const int *nums, int n, int limit);
//// v1
int min_moves(const int *nums, int n, int limit) {
    int best = n;
    for (int target = 2; target <= 2 * limit; target++) {
        int moves = 0;
        for (int i = 0; i < n / 2; i++) {
            int a = nums[i], b = nums[n - 1 - i];
            if (a + b == target) continue;
            moves += target > imin(a, b) && target <= imax(a, b) + limit ? 1 : 2;
        }
        best = imin(best, moves);
    }
    return best;
}
//// v2
int min_moves(const int *nums, int n, int limit) {
    int *change = xcalloc(2 * (size_t)limit + 2, sizeof *change);
    for (int i = 0; i < n / 2; i++) {
        int a = imin(nums[i], nums[n - 1 - i]), b = imax(nums[i], nums[n - 1 - i]);
        change[a + 1]--;         /* from 2 moves to 1 */
        change[a + b]--;         /* to 0 */
        change[a + b + 1]++;     /* back to 1 */
        change[b + limit + 1]++; /* back to 2 */
    }
    int moves = n, best = n;
    for (int target = 2; target <= 2 * limit; target++) {
        moves += change[target];
        best = imin(best, moves);
    }
    free(change);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_moves(INTS(1, 2, 4, 3), 4));
    CHECK_INT(2, min_moves(INTS(1, 2, 2, 1), 2));
    CHECK_INT(0, min_moves(INTS(1, 2, 1, 2), 2));
}
