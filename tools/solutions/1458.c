//// h
/*
 * Chooses subsequences of the same length, not empty, from nums1 (m numbers) and nums2 (n numbers). Returns the largest sum
 * of the products of their numbers.
 */
int max_dot_product(const int *nums1, int m, const int *nums2, int n);
//// v1
/* Returns the largest sum of further products, or 0 without any. */
static int rest(const int *a, int m, const int *b, int n, int from1, int from2) {
    int best = 0;
    for (int i = from1; i < m; i++) {
        for (int j = from2; j < n; j++) best = imax(best, a[i] * b[j] + rest(a, m, b, n, i + 1, j + 1));
    }
    return best;
}

int max_dot_product(const int *nums1, int m, const int *nums2, int n) {
    int best = INT_MIN;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) best = imax(best, nums1[i] * nums2[j] + rest(nums1, m, nums2, n, i + 1, j + 1));
    }
    return best;
}
//// v2
int max_dot_product(const int *nums1, int m, const int *nums2, int n) {
    int *best = xmalloc(((size_t)n + 1) * sizeof *best); /* for each prefix of nums2 */
    for (int j = 0; j <= n; j++) best[j] = INT_MIN;
    for (int i = 0; i < m; i++) {
        int diagonal = INT_MIN;
        for (int j = 1; j <= n; j++) {
            int above = best[j], paired = nums1[i] * nums2[j - 1] + imax(0, diagonal);
            best[j] = imax(paired, imax(above, best[j - 1]));
            diagonal = above;
        }
    }
    int result = best[n];
    free(best);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(18, max_dot_product(INTS(2, 1, -2, 5), INTS(3, 0, -6)));
    CHECK_INT(21, max_dot_product(INTS(3, -2), INTS(2, -6, 7)));
    CHECK_INT(-1, max_dot_product(INTS(-1, -1), INTS(1, 1)));
}
