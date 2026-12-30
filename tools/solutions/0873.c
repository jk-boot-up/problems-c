//// h
/*
 * arr is strictly increasing. Returns the length of its longest subsequence of at least 3 numbers in which each one is the
 * sum of the two before it, or 0.
 */
int len_longest_fib_subseq(const int *arr, int n);
//// v1
int len_longest_fib_subseq(const int *arr, int n) {
    HashMap values = {0};
    int best = 0;
    for (int i = 0; i < n; i++) map_add(&values, arr[i]);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int a = arr[i], b = arr[j], length = 2;
            while (map_has(&values, (long long)a + b)) {
                b += a;
                a = b - a;
                length++;
            }
            if (length > 2) best = imax(best, length);
        }
    }
    map_free(&values);
    return best;
}
//// v2
int len_longest_fib_subseq(const int *arr, int n) {
    int (*length)[n] = xcalloc((size_t)n, sizeof *length), best = 0; /* length[j][k]: ending with arr[j] and arr[k] */
    for (int k = 2; k < n; k++) {
        for (int i = 0, j = k - 1; i < j;) {
            int sum = arr[i] + arr[j];
            if (sum < arr[k]) {
                i++;
            } else if (sum > arr[k]) {
                j--;
            } else {
                length[j][k] = imax(2, length[i][j]) + 1;
                best = imax(best, length[j][k]);
                i++;
                j--;
            }
        }
    }
    free(length);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(5, len_longest_fib_subseq(INTS(1, 2, 3, 4, 5, 6, 7, 8)));
    CHECK_INT(3, len_longest_fib_subseq(INTS(1, 3, 7, 11, 12, 14, 18)));
    CHECK_INT(0, len_longest_fib_subseq(INTS(1, 2, 4)));
}
