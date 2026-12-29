//// h
/*
 * After deleting any numbers (not all), a contiguous part without equal numbers is chosen. Returns the largest possible sum;
 * all numbers are from -100 to 100.
 */
int max_sum(const int *nums, int n);
//// v1
int max_sum(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    sort_ints(sorted, n);
    int sum = sorted[n - 1];
    for (int i = n - 2; i >= 0 && sorted[i] > 0; i--) {
        if (sorted[i] != sorted[i + 1]) sum += sorted[i];
    }
    free(sorted);
    return sum;
}
//// v2
int max_sum(const int *nums, int n) {
    bool used[101] = {false};
    int sum = 0, largest = nums[0];
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        largest = imax(largest, x);
        if (x <= 0 || used[x]) continue;
        used[x] = true;
        sum += x;
    }
    return largest > 0 ? sum : largest;
}
//// test
TEST(examples) {
    CHECK_INT(15, max_sum(INTS(1, 2, 3, 4, 5)));
    CHECK_INT(1, max_sum(INTS(1, 1, 0, 1, 1)));
    CHECK_INT(3, max_sum(INTS(1, 2, -1, -2, 1, 0, -1)));
    CHECK_INT(-5, max_sum(INTS(-100, -5, -5)));
}
