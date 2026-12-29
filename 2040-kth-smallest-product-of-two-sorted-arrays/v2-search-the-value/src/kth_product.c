#include "kth_product.h"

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
