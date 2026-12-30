//// h
/*
 * Both arrays are sorted; their numbers are from -100,000 to 100,000. Returns the k-th smallest product of a number of nums1
 * and one of nums2.
 */
long long kth_smallest_product(const int *nums1, int m, const int *nums2, int n, long long k);
//// v1
long long kth_smallest_product(const int *nums1, int m, const int *nums2, int n, long long k) {
    size_t size = (size_t)m * (size_t)n;
    long long *products = xmalloc(size * sizeof *products), *next = products;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) *next++ = (long long)nums1[i] * nums2[j];
    }
    qsort(products, size, sizeof *products, cmp_ll);
    long long result = products[k - 1];
    free(products);
    return result;
}
//// v2
/* Returns the number of products of at most v. */
static long long count_up_to(const int *nums1, int m, const int *nums2, int n, long long v) {
    long long total = 0;
    for (int i = 0; i < m; i++) {
        long long a = nums1[i];
        int lo = 0, hi = n; /* first index at which "product <= v" changes */
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if ((a * nums2[mid] <= v) == (a >= 0)) lo = mid + 1; else hi = mid;
        }
        total += a >= 0 ? lo : n - lo;
    }
    return total;
}

long long kth_smallest_product(const int *nums1, int m, const int *nums2, int n, long long k) {
    long long lo = -10000000000, hi = 10000000000;
    while (lo < hi) {
        long long v = lo + (hi - lo) / 2;
        if (count_up_to(nums1, m, nums2, n, v) >= k) hi = v; else lo = v + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(8, kth_smallest_product(INTS(2, 5), INTS(3, 4), 2));
    CHECK_INT(0, kth_smallest_product(INTS(-4, -2, 0, 3), INTS(2, 4), 6));
    CHECK_INT(-6, kth_smallest_product(INTS(-2, -1, 0, 1, 2), INTS(-3, -1, 2, 4, 5), 3));
    CHECK_INT(10000000000, kth_smallest_product(INTS(-100000, 100000), INTS(-100000, 100000), 4));
}
