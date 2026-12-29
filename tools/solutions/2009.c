//// h
/*
 * Returns how many numbers must be replaced so that all n are different and the largest minus the smallest is n - 1.
 */
int min_operations(const int *nums, int n);
//// v1
int min_operations(const int *nums, int n) {
    HashMap values = {0};
    int keep = 0;
    for (int i = 0; i < n; i++) map_add(&values, nums[i]);
    for (MapEntry *x = NULL; (x = map_next(&values, x));) {
        int inside = 0;
        for (MapEntry *y = NULL; (y = map_next(&values, y));) inside += y->key >= x->key && y->key - x->key < n;
        keep = imax(keep, inside);
    }
    map_free(&values);
    return n - keep;
}
//// v2
int min_operations(const int *nums, int n) {
    int *sorted = copy_ints(nums, n), m = 1, keep = 0;
    sort_ints(sorted, n);
    for (int i = 1; i < n; i++) {
        if (sorted[i] != sorted[m - 1]) sorted[m++] = sorted[i]; /* drop repeated values */
    }
    for (int from = 0, to = 0; to < m; to++) {
        while (sorted[to] - sorted[from] >= n) from++;
        keep = imax(keep, to - from + 1);
    }
    free(sorted);
    return n - keep;
}
//// test
TEST(examples) {
    CHECK_INT(0, min_operations(INTS(4, 2, 5, 3)));
    CHECK_INT(1, min_operations(INTS(1, 2, 3, 5, 6)));
    CHECK_INT(3, min_operations(INTS(1, 10, 100, 1000)));
    CHECK_INT(2, min_operations(INTS(7, 7, 7)));
    CHECK_INT(0, min_operations(INTS(5)));
}
