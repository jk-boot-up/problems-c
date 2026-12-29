//// h
/* One operation moves 1 from a number (> 0) to its left neighbour. Returns the smallest possible maximum. */
int minimize_array_value(const int *nums, int n);
//// v1
static bool possible(const int *nums, int n, int limit) {
    long long excess = 0; /* what must be moved to the left */
    for (int i = n - 1; i > 0; i--) excess = lmax(0, excess + nums[i] - limit);
    return excess + nums[0] <= limit;
}

int minimize_array_value(const int *nums, int n) {
    int lo = 0, hi = 0;
    for (int i = 0; i < n; i++) hi = imax(hi, nums[i]);
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (possible(nums, n, mid)) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// v2
int minimize_array_value(const int *nums, int n) {
    long long sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        sum += nums[i];
        best = lmax(best, (sum + i) / (i + 1));
    }
    return (int)best;
}
//// test
TEST(examples) {
    CHECK_INT(5, minimize_array_value(INTS(3, 7, 1, 6)));
    CHECK_INT(10, minimize_array_value(INTS(10, 1)));
    CHECK_INT(1000000000, minimize_array_value(INTS(1000000000, 1000000000, 1000000000)));
    CHECK_INT(3, minimize_array_value(INTS(0, 0, 8)));
}
