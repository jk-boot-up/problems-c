//// h
/*
 * A path starts at the first number of one of the two ascending arrays and goes to its end; at a common value it may change
 * to the other array. Returns the largest sum of the numbers on a path, modulo 1,000,000,007.
 */
int max_sum(const int *nums1, int m, const int *nums2, int n);
//// v1
int max_sum(const int *nums1, int m, const int *nums2, int n) {
    HashMap place = {0}; /* value -> index in nums2 */
    for (int j = 0; j < n; j++) map_put(&place, nums2[j], j);
    long long *a = xcalloc((size_t)m + 1, sizeof *a), *b = xcalloc((size_t)n + 1, sizeof *b); /* best sum from each index on */
    int j = n - 1;
    for (int i = m - 1; i >= 0; i--) {
        int partner = (int)map_get(&place, nums1[i], -1);
        if (partner < 0) {
            a[i] = nums1[i] + a[i + 1];
            continue;
        }
        for (; j > partner; j--) b[j] = nums2[j] + b[j + 1];
        a[i] = b[partner] = nums1[i] + lmax(a[i + 1], b[partner + 1]);
        j = partner - 1;
    }
    for (; j >= 0; j--) b[j] = nums2[j] + b[j + 1];
    int result = (int)(lmax(a[0], b[0]) % 1000000007);
    map_free(&place);
    free(a);
    free(b);
    return result;
}
//// v2
int max_sum(const int *nums1, int m, const int *nums2, int n) {
    long long a = 0, b = 0; /* best sums of the paths that end in each array */
    int i = 0, j = 0;
    while (i < m || j < n) {
        if (j == n || (i < m && nums1[i] < nums2[j])) {
            a += nums1[i++];
        } else if (i == m || nums2[j] < nums1[i]) {
            b += nums2[j++];
        } else {
            a = b = lmax(a, b) + nums1[i++];
            j++;
        }
    }
    return (int)(lmax(a, b) % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(30, max_sum(INTS(2, 4, 5, 8, 10), INTS(4, 6, 8, 9)));
    CHECK_INT(109, max_sum(INTS(1, 3, 5, 7, 9), INTS(3, 5, 100)));
    CHECK_INT(40, max_sum(INTS(1, 2, 3, 4, 5), INTS(6, 7, 8, 9, 10)));
}
