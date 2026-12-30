//// h
/* Returns the sum of the divisors of all numbers in the array that have exactly four divisors. */
int sum_four_divisors(const int *nums, int n);
//// v1
int sum_four_divisors(const int *nums, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) {
        int x = nums[i], pairs = 0, sum = 1 + x;
        for (int d = 2; d * d <= x && pairs < 2; d++) {
            if (x % d != 0) continue;
            pairs += d * d == x ? 2 : 1; /* a square root would give an odd number of divisors */
            sum += d + x / d;
        }
        if (pairs == 1) total += sum;
    }
    return total;
}
//// v2
int sum_four_divisors(const int *nums, int n) {
    int max = 0, total = 0;
    for (int i = 0; i < n; i++) max = imax(max, nums[i]);
    int *count = xcalloc((size_t)max + 1, sizeof *count), *sum = xcalloc((size_t)max + 1, sizeof *sum); /* of the divisors */
    for (int d = 1; d <= max; d++) {
        for (int m = d; m <= max; m += d) {
            count[m]++;
            sum[m] += d;
        }
    }
    for (int i = 0; i < n; i++) total += count[nums[i]] == 4 ? sum[nums[i]] : 0;
    free(count);
    free(sum);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(32, sum_four_divisors(INTS(21, 4, 7)));
    CHECK_INT(64, sum_four_divisors(INTS(21, 21)));
    CHECK_INT(0, sum_four_divisors(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(33, sum_four_divisors(INTS(8, 10, 16)));
}
