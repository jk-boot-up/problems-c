#include "max_dot_product.h"

#include <limits.h>

#include "util.h"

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
