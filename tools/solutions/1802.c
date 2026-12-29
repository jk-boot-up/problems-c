//// h
/*
 * An array of n positive numbers has a sum of at most max_sum; neighbours differ by at most 1. Returns the largest possible
 * number at the index.
 */
int max_value(int n, int index, int max_sum);
//// v1
int max_value(int n, int index, int max_sum) {
    int value = 1, left = index, right = index, rest = max_sum - n;
    while (right - left + 1 < n && rest >= right - left + 1) {
        rest -= right - left + 1;
        value++;
        left = imax(0, left - 1);
        right = imin(n - 1, right + 1);
    }
    return right - left + 1 == n ? value + rest / n : value;
}
//// v2
/* Returns the smallest sum of the cells on one side of the peak. */
static long long side(long long peak, long long length) {
    long long falling = lmin(peak - 1, length);
    return falling * (peak - 1 + peak - falling) / 2 + (length - falling);
}

int max_value(int n, int index, int max_sum) {
    int lo = 1, hi = max_sum;
    while (lo < hi) {
        int v = hi - (hi - lo) / 2;
        if (v + side(v, index) + side(v, n - 1 - index) <= max_sum) lo = v; else hi = v - 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(2, max_value(4, 2, 6));
    CHECK_INT(3, max_value(6, 1, 10));
    CHECK_INT(24, max_value(1, 0, 24));
    CHECK_INT(7, max_value(3, 2, 18));
    CHECK_INT(1, max_value(5, 0, 5));
}
