//// h
/*
 * Changes the sign of a number exactly k times; the same number can be chosen again. All are from -100 to 100. Returns the
 * largest possible sum.
 */
int largest_sum_after_k_negations(const int *nums, int n, int k);
//// v1
int largest_sum_after_k_negations(const int *nums, int n, int k) {
    int *sorted = copy_ints(nums, n), sum = 0, smallest = INT_MAX;
    sort_ints(sorted, n);
    for (int i = 0; i < n && k > 0 && sorted[i] < 0; i++, k--) sorted[i] = -sorted[i];
    for (int i = 0; i < n; i++) {
        sum += sorted[i];
        smallest = imin(smallest, abs(sorted[i]));
    }
    free(sorted);
    return k % 2 == 0 ? sum : sum - 2 * smallest;
}
//// v2
int largest_sum_after_k_negations(const int *nums, int n, int k) {
    int count[201] = {0}, sum = 0, smallest = 100; /* count[x + 100]: how often x occurs */
    for (int i = 0; i < n; i++) {
        count[nums[i] + 100]++;
        sum += nums[i];
        smallest = imin(smallest, abs(nums[i]));
    }
    for (int x = -100; x < 0 && k > 0; x++) {
        int flips = imin(k, count[x + 100]);
        sum -= 2 * x * flips;
        k -= flips;
    }
    return k % 2 == 0 ? sum : sum - 2 * smallest;
}
//// test
TEST(examples) {
    CHECK_INT(5, largest_sum_after_k_negations(INTS(4, 2, 3), 1));
    CHECK_INT(6, largest_sum_after_k_negations(INTS(3, -1, 0, 2), 3));
    CHECK_INT(13, largest_sum_after_k_negations(INTS(2, -3, -1, 5, -4), 2));
    CHECK_INT(3, largest_sum_after_k_negations(INTS(-2, -3, 2), 3));
}
