//// h
/* Returns the number of pairs of different indices whose numbers have a sum from lower to upper. */
long long count_fair_pairs(const int *nums, int n, int lower, int upper);
//// v1
long long count_fair_pairs(const int *nums, int n, int lower, int upper) {
    long long pairs = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) {
            long long sum = (long long)nums[i] + nums[j];
            pairs += lower <= sum && sum <= upper;
        }
    }
    return pairs;
}
//// v2
/* Returns the number of pairs with at most this sum. */
static long long count_up_to(const int *sorted, int n, long long limit) {
    long long pairs = 0;
    for (int l = 0, r = n - 1; l < r;) {
        if ((long long)sorted[l] + sorted[r] <= limit) pairs += r - l++;
        else r--;
    }
    return pairs;
}

long long count_fair_pairs(const int *nums, int n, int lower, int upper) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    long long pairs = count_up_to(sorted, n, upper) - count_up_to(sorted, n, lower - 1LL);
    free(sorted);
    return pairs;
}
//// sub
**O(1)** — besides sorting. => **O(n)** — the sorted copy.
//// test
TEST(examples) {
    CHECK_INT(6, count_fair_pairs(INTS(0, 1, 7, 4, 4, 5), 3, 6));
    CHECK_INT(1, count_fair_pairs(INTS(1, 7, 9, 2, 5), 11, 11));
    CHECK_INT(0, count_fair_pairs(INTS(3), 0, 10));
    CHECK_INT(3, count_fair_pairs(INTS(-1, -1, -1), -2, -2));
}
