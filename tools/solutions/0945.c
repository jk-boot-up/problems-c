//// h
/* One move raises a number (>= 0) by 1. Returns the fewest moves until all numbers are different. */
int min_increment_for_unique(const int *nums, int n);
//// v1
int min_increment_for_unique(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), moves = 0, next = 0; /* next: the smallest free number */
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) {
        next = imax(next, sorted[i]);
        moves += next - sorted[i];
        next++;
    }
    free(sorted);
    return moves;
}
//// v2
int min_increment_for_unique(const int *nums, int n) {
    int max = 0, carried = 0, moves = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count);
    for (int i = 0; i < n; i++) count[nums[i]]++;
    for (int x = 0; x <= max; x++) {
        carried = imax(0, carried + count[x] - 1);
        moves += carried;
    }
    free(count);
    return moves + carried * (carried - 1) / 2;
}
//// test
TEST(examples) {
    CHECK_INT(1, min_increment_for_unique(INTS(1, 2, 2)));
    CHECK_INT(6, min_increment_for_unique(INTS(3, 2, 1, 2, 1, 7)));
    CHECK_INT(0, min_increment_for_unique(INTS(5)));
    CHECK_INT(6, min_increment_for_unique(INTS(4, 4, 4, 4)));
}
