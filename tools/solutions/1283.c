//// h
/* Returns the smallest divisor for which the sum of all quotients, each rounded up, is at most threshold (>= n). */
int smallest_divisor(const int *nums, int n, int threshold);
//// v1
static long long quotients(const int *nums, int n, int divisor) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += (nums[i] + divisor - 1) / divisor;
    return sum;
}

int smallest_divisor(const int *nums, int n, int threshold) {
    int divisor = 1;
    while (quotients(nums, n, divisor) > threshold) divisor++;
    return divisor;
}
//// v2
static long long quotients(const int *nums, int n, int divisor) {
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += (nums[i] + divisor - 1) / divisor;
    return sum;
}

int smallest_divisor(const int *nums, int n, int threshold) {
    int lo = 1, hi = 1;
    for (int i = 0; i < n; i++) hi = imax(hi, nums[i]);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (quotients(nums, n, mid) <= threshold) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(5, smallest_divisor(INTS(1, 2, 5, 9), 6));
    CHECK_INT(44, smallest_divisor(INTS(44, 22, 33, 11, 1), 5));
    CHECK_INT(1, smallest_divisor(INTS(21212, 10101, 12121), 1000000));
    CHECK_INT(3, smallest_divisor(INTS(2, 3, 5, 7, 11), 11));
    CHECK_INT(1000000, smallest_divisor(INTS(1000000), 1));
}
