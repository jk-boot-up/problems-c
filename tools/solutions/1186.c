//// h
/*
 * Returns the largest sum of a contiguous part from which at most one number may be deleted; at least one number has to be
 * left.
 */
int maximum_sum(const int *arr, int n);
//// v1
int maximum_sum(const int *arr, int n) {
    int *end = copy_ints(arr, n), *start = copy_ints(arr, n), best = arr[0]; /* best sums ending and starting here */
    for (int i = 1; i < n; i++) {
        end[i] += imax(0, end[i - 1]);
        best = imax(best, end[i]);
    }
    for (int i = n - 2; i >= 0; i--) start[i] += imax(0, start[i + 1]);
    for (int i = 1; i < n - 1; i++) best = imax(best, end[i - 1] + start[i + 1]);
    free(end);
    free(start);
    return best;
}
//// v2
int maximum_sum(const int *arr, int n) {
    int full = arr[0], cut = arr[0], best = arr[0]; /* best sums ending here, without and with a deletion */
    for (int i = 1; i < n; i++) {
        cut = imax(full, cut + arr[i]);
        full = imax(full, 0) + arr[i];
        best = imax(best, imax(full, cut));
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(4, maximum_sum(INTS(1, -2, 0, 3)));
    CHECK_INT(3, maximum_sum(INTS(1, -2, -2, 3)));
    CHECK_INT(-1, maximum_sum(INTS(-1, -1, -1, -1)));
    CHECK_INT(-5, maximum_sum(INTS(-5)));
    CHECK_INT(12, maximum_sum(INTS(4, -9, 8, -1)));
}
