//// h
/*
 * Cuts the array into parts of at most k numbers and replaces each number by the largest one of its part. Returns the
 * largest possible sum.
 */
int max_sum_after_partitioning(const int *arr, int n, int k);
//// v1
int max_sum_after_partitioning(const int *arr, int n, int k) {
    int max = 0, best = 0;
    for (int length = 1; length <= imin(n, k); length++) { /* of the first part */
        max = imax(max, arr[length - 1]);
        best = imax(best, max * length + max_sum_after_partitioning(arr + length, n - length, k));
    }
    return best;
}
//// v2
int max_sum_after_partitioning(const int *arr, int n, int k) {
    int *best = xcalloc((size_t)n + 1, sizeof *best); /* best[i]: for the first i numbers */
    for (int i = 1; i <= n; i++) {
        int max = 0;
        for (int length = 1; length <= imin(k, i); length++) {
            max = imax(max, arr[i - length]);
            best[i] = imax(best[i], best[i - length] + max * length);
        }
    }
    int result = best[n];
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(84, max_sum_after_partitioning(INTS(1, 15, 7, 9, 2, 5, 10), 3));
    CHECK_INT(83, max_sum_after_partitioning(INTS(1, 4, 1, 5, 7, 3, 6, 1, 9, 9, 3), 4));
    CHECK_INT(1, max_sum_after_partitioning(INTS(1), 1));
}
