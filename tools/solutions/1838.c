//// h
/* Each step adds 1 to one number. Returns how often one value can occur at most after up to k steps. */
int max_frequency(const int *nums, int n, int k);
//// v1
int max_frequency(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n), best = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i++) { /* raise the numbers in front to a[i] */
        int left = k, j = i;
        for (; j >= 0 && a[i] - a[j] <= left; j--) left -= a[i] - a[j];
        best = imax(best, i - j);
    }
    free(a);
    return best;
}
//// v2
int max_frequency(const int *nums, int n, int k) {
    int *a = copy_ints(nums, n), lo = 0, best = 0;
    long long sum = 0;
    sort_ints(a, n);
    for (int hi = 0; hi < n; hi++) {
        sum += a[hi];
        while ((long long)a[hi] * (hi - lo + 1) - sum > k) sum -= a[lo++];
        best = imax(best, hi - lo + 1);
    }
    free(a);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(3, max_frequency(INTS(1, 2, 4), 5));
    CHECK_INT(2, max_frequency(INTS(1, 4, 8, 13), 5));
    CHECK_INT(1, max_frequency(INTS(3, 9, 6), 2));
    CHECK_INT(4, max_frequency(INTS(7, 7, 7, 7), 1));
}
