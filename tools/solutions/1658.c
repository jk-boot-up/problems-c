//// h
/* Each step removes the first or the last of the positive numbers. Returns the fewest steps to remove exactly the sum x, or -1. */
int min_operations(const int *nums, int n, int x);
//// v1
int min_operations(const int *nums, int n, int x) {
    HashMap front = {0}; /* sum of the first numbers -> how many they are */
    int sum = 0, best = n + 1;
    map_put(&front, 0, 0);
    for (int i = 0; i < n; i++) map_put(&front, sum += nums[i], i + 1);
    sum = 0;
    for (int taken = 0; taken <= n; taken++) { /* taken from the end */
        int first = (int)map_get(&front, x - sum, n + 1);
        if (first + taken <= n) best = imin(best, first + taken);
        if (taken < n) sum += nums[n - 1 - taken];
    }
    map_free(&front);
    return best > n ? -1 : best;
}
//// v2
int min_operations(const int *nums, int n, int x) {
    long long need = -(long long)x, sum = 0; /* need = sum of the numbers that stay */
    for (int i = 0; i < n; i++) need += nums[i];
    if (need < 0) return -1;
    int best = need == 0 ? 0 : -1, lo = 0;
    for (int hi = 0; hi < n; hi++) {
        sum += nums[hi];
        while (sum > need) sum -= nums[lo++];
        if (sum == need) best = imax(best, hi - lo + 1);
    }
    return best < 0 ? -1 : n - best;
}
//// test
TEST(examples) {
    CHECK_INT(2, min_operations(INTS(1, 1, 4, 2, 3), 5));
    CHECK_INT(-1, min_operations(INTS(5, 6, 7, 8, 9), 4));
    CHECK_INT(5, min_operations(INTS(3, 2, 20, 1, 1, 3), 10));
    CHECK_INT(-1, min_operations(INTS(1, 1), 3));
    CHECK_INT(1, min_operations(INTS(5), 5));
    CHECK_INT(3, min_operations(INTS(1, 2, 3), 6));
}
