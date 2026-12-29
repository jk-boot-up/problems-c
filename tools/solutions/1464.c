//// h
/* Returns the largest (nums[i] - 1) * (nums[j] - 1) for two different indices. All numbers are >= 1. */
int max_product(const int *nums, int n);
//// v1
int max_product(const int *nums, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) best = imax(best, (nums[i] - 1) * (nums[j] - 1));
    }
    return best;
}
//// v2
int max_product(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int product = (sorted[n - 1] - 1) * (sorted[n - 2] - 1);
    free(sorted);
    return product;
}
//// v3
int max_product(const int *nums, int n) {
    int first = 0, second = 0;
    for (int i = 0; i < n; i++) {
        if (nums[i] > first) {
            second = first;
            first = nums[i];
        } else if (nums[i] > second) {
            second = nums[i];
        }
    }
    return (first - 1) * (second - 1);
}
//// test
TEST(examples) {
    CHECK_INT(12, max_product(INTS(3, 4, 5, 2)));
    CHECK_INT(16, max_product(INTS(1, 5, 4, 5)));
    CHECK_INT(12, max_product(INTS(3, 7)));
    CHECK_INT(0, max_product(INTS(1, 1)));
}
