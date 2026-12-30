//// h
/* Returns the number of contiguous parts whose sum is a multiple of k. */
int subarrays_div_by_k(const int *nums, int n, int k);
//// v1
int subarrays_div_by_k(const int *nums, int n, int k) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int sum = 0;
        for (int j = i; j < n; j++) {
            sum += nums[j];
            total += sum % k == 0;
        }
    }
    return total;
}
//// v2
int subarrays_div_by_k(const int *nums, int n, int k) {
    int *seen = xcalloc((size_t)k, sizeof *seen), remainder = 0, total = 0;
    seen[0] = 1;
    for (int i = 0; i < n; i++) {
        remainder = (remainder + nums[i]) % k;
        if (remainder < 0) remainder += k;
        total += seen[remainder]++;
    }
    free(seen);
    return total;
}
//// sub
Java's `%` can be negative, so use `floorMod`. => In C, `%` gives a negative result for a negative sum, so add `k` in this case.
//// test
TEST(examples) {
    CHECK_INT(7, subarrays_div_by_k(INTS(4, 5, 0, -2, -3, 1), 5));
    CHECK_INT(0, subarrays_div_by_k(INTS(5), 9));
    CHECK_INT(2, subarrays_div_by_k(INTS(-1, 2, 9), 2));
    CHECK_INT(6, subarrays_div_by_k(INTS(0, 0, 0), 3));
}
