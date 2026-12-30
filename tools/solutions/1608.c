//// h
/* Returns the x for which exactly x of the n numbers (>= 0) are at least x, or -1. */
int special_array(const int *nums, int n);
//// v1
int special_array(const int *nums, int n) {
    for (int x = 1; x <= n; x++) {
        int at_least = 0;
        for (int i = 0; i < n; i++) at_least += nums[i] >= x;
        if (at_least == x) return x;
    }
    return -1;
}
//// v2
int special_array(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), found = -1;
    sort_ints(sorted, n);
    for (int i = 0; i < n && found < 0; i++) {
        int x = n - i;
        if (sorted[i] >= x && (i == 0 || sorted[i - 1] < x)) found = x;
    }
    free(sorted);
    return found;
}
//// v3
int special_array(const int *nums, int n) {
    int *count = xcalloc((size_t)n + 1, sizeof *count), at_least = 0, found = -1;
    for (int i = 0; i < n; i++) count[imin(nums[i], n)]++;
    for (int x = n; x > 0 && found < 0; x--) {
        at_least += count[x];
        if (at_least == x) found = x;
    }
    free(count);
    return found;
}
//// test
TEST(examples) {
    CHECK_INT(2, special_array(INTS(3, 5)));
    CHECK_INT(-1, special_array(INTS(0, 0)));
    CHECK_INT(3, special_array(INTS(0, 4, 3, 0, 4)));
    CHECK_INT(-1, special_array(INTS(3, 6, 7, 7, 0)));
}
