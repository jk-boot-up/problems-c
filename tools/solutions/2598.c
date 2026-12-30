//// h
/*
 * value may be added to or subtracted from each of the n numbers as often as wanted. Returns the largest possible smallest
 * number >= 0 that is missing.
 */
int find_smallest_integer(const int *nums, int n, int value);
//// v1
int find_smallest_integer(const int *nums, int n, int value) {
    bool *used = xcalloc((size_t)n, sizeof *used);
    int mex = 0;
    for (;; mex++) {
        int i = 0;
        while (i < n && (used[i] || (nums[i] - mex) % value != 0)) i++;
        if (i == n) break;
        used[i] = true;
    }
    free(used);
    return mex;
}
//// v2
int find_smallest_integer(const int *nums, int n, int value) {
    int *supply = xcalloc((size_t)value, sizeof *supply), mex = 0;
    for (int i = 0; i < n; i++) supply[(nums[i] % value + value) % value]++;
    while (supply[mex % value]-- > 0) mex++;
    free(supply);
    return mex;
}
//// sub
For negative numbers, `Math.floorMod` gives the right remainder. => For negative numbers, `%` gives a remainder of at most 0; adding `value` and taking the remainder again corrects it.
//// test
TEST(examples) {
    CHECK_INT(4, find_smallest_integer(INTS(1, -10, 7, 13, 6, 8), 5));
    CHECK_INT(2, find_smallest_integer(INTS(1, -10, 7, 13, 6, 8), 7));
    CHECK_INT(3, find_smallest_integer(INTS(5, 5, 5), 1));
    CHECK_INT(0, find_smallest_integer(INTS(1), 2));
}
