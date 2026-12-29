//// h
/* Splits the 2k numbers (-10,000 to 10,000) into pairs and returns the largest possible sum of the pairs' minima. */
int array_pair_sum(const int *nums, int n);
//// v1
int array_pair_sum(const int *nums, int n) {
    int *a = copy_ints(nums, n), sum = 0;
    sort_ints(a, n);
    for (int i = 0; i < n; i += 2) sum += a[i];
    free(a);
    return sum;
}
//// v2
enum { LIMIT = 10000 };

int array_pair_sum(const int *nums, int n) {
    int count[2 * LIMIT + 1] = {0}, sum = 0;
    for (int i = 0; i < n; i++) count[nums[i] + LIMIT]++;
    bool first = true; /* the next number is the smaller one of its pair */
    for (int i = 0; i <= 2 * LIMIT; i++) {
        for (int k = count[i]; k > 0; k--) {
            if (first) sum += i - LIMIT;
            first = !first;
        }
    }
    return sum;
}
//// test
TEST(examples) {
    CHECK_INT(4, array_pair_sum(INTS(1, 4, 3, 2)));
    CHECK_INT(9, array_pair_sum(INTS(6, 2, 6, 5, 1, 2)));
}
