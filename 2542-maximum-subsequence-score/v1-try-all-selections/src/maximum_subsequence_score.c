#include "maximum_subsequence_score.h"

#include <limits.h>

#include "util.h"

static long long best(const int *a, const int *b, int n, int i, int left, long long sum, int least) {
    if (left == 0) return sum * least;
    if (i == n) return -1;
    long long take = best(a, b, n, i + 1, left - 1, sum + a[i], imin(least, b[i]));
    return lmax(take, best(a, b, n, i + 1, left, sum, least));
}

long long max_score(const int *nums1, const int *nums2, int n, int k) {
    return best(nums1, nums2, n, 0, k, 0, INT_MAX);
}
