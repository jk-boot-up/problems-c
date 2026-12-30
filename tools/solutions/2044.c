//// h
/* Returns the number of subsets (chosen by index, not empty) of the n <= 16 numbers whose OR is as large as possible. */
int count_max_or_subsets(const int *nums, int n);
//// v1
int count_max_or_subsets(const int *nums, int n) {
    int all = 1 << n, count = 0, *or = xcalloc((size_t)all, sizeof *or);
    for (int mask = 1; mask < all; mask++) or[mask] = or[mask & (mask - 1)] | nums[__builtin_ctz((unsigned)mask)];
    for (int mask = 0; mask < all; mask++) count += or[mask] == or[all - 1];
    free(or);
    return count;
}
//// v2
static int count(const int *nums, int n, int or, int max) {
    if (or == max) return 1 << n; /* the other numbers do not matter */
    if (n == 0) return 0;
    return count(nums + 1, n - 1, or, max) + count(nums + 1, n - 1, or | nums[0], max);
}

int count_max_or_subsets(const int *nums, int n) {
    int max = 0;
    for (int i = 0; i < n; i++) max |= nums[i];
    return count(nums, n, 0, max);
}
//// test
TEST(examples) {
    CHECK_INT(2, count_max_or_subsets(INTS(3, 1)));
    CHECK_INT(7, count_max_or_subsets(INTS(2, 2, 2)));
    CHECK_INT(6, count_max_or_subsets(INTS(3, 2, 1, 5)));
    CHECK_INT(1, count_max_or_subsets(INTS(4)));
}
