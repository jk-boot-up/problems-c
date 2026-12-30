//// h
/*
 * Up to k1 times a number of nums1 and up to k2 times a number of nums2 may change by 1. Returns the smallest possible sum
 * of (nums1[i] - nums2[i])^2.
 */
long long min_sum_square_diff(const int *nums1, const int *nums2, int n, int k1, int k2);
//// v1
long long min_sum_square_diff(const int *nums1, const int *nums2, int n, int k1, int k2) {
    int *d = xmalloc((size_t)n * sizeof *d), i = n - 1; /* the differences from i on are lowered to height */
    for (int k = 0; k < n; k++) d[k] = abs(nums1[k] - nums2[k]);
    sort_ints(d, n);
    long long steps = (long long)k1 + k2, sum = 0, height = d[i];
    while (height > 0) {
        while (i > 0 && d[i - 1] >= height) i--;
        long long width = n - i, next = i > 0 ? d[i - 1] : 0, cost = width * (height - next);
        if (cost > steps) { /* not enough for the whole level */
            height -= steps / width;
            long long lower = steps % width;
            sum = lower * (height - 1) * (height - 1) + (width - lower) * height * height;
            break;
        }
        steps -= cost;
        height = next;
    }
    for (int j = 0; j < i && height > 0; j++) sum += (long long)d[j] * d[j];
    free(d);
    return sum;
}
//// v2
enum { MAX = 100000 };

long long min_sum_square_diff(const int *nums1, const int *nums2, int n, int k1, int k2) {
    long long steps = (long long)k1 + k2, sum = 0;
    long long *count = xcalloc(MAX + 1, sizeof *count); /* number of pairs with each difference */
    for (int i = 0; i < n; i++) count[abs(nums1[i] - nums2[i])]++;
    for (long long d = MAX; d > 0; d--) {
        long long lowered = lmin(steps, count[d]);
        steps -= lowered;
        count[d - 1] += lowered;
        sum += (count[d] - lowered) * d * d;
    }
    free(count);
    return sum;
}
//// test
TEST(examples) {
    CHECK_INT(579, min_sum_square_diff((int[]){1, 2, 3, 4}, (int[]){2, 10, 20, 19}, 4, 0, 0));
    CHECK_INT(43, min_sum_square_diff((int[]){1, 4, 10, 12}, (int[]){5, 8, 6, 9}, 4, 1, 1));
    CHECK_INT(0, min_sum_square_diff((int[]){1, 2}, (int[]){5, 5}, 2, 1000000000, 1000000000));
    CHECK_INT(9999800001, min_sum_square_diff((int[]){100000}, (int[]){0}, 1, 1, 0));
}
