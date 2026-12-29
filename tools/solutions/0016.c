//// h
/* Returns the sum of three of the n >= 3 values that is nearest to target. */
int three_sum_closest(const int *nums, int n, int target);
//// v1
int three_sum_closest(const int *nums, int n, int target) {
    int best = nums[0] + nums[1] + nums[2];
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) {
                int sum = nums[i] + nums[j] + nums[k];
                if (abs(sum - target) < abs(best - target)) best = sum;
            }
        }
    }
    return best;
}
//// v2
int three_sum_closest(const int *nums, int n, int target) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int best = a[0] + a[1] + a[2];
    for (int i = 0; i < n - 2 && best != target; i++) {
        int l = i + 1, r = n - 1;
        while (l < r && best != target) {
            int sum = a[i] + a[l] + a[r];
            if (abs(sum - target) < abs(best - target)) best = sum;
            if (sum < target) l++; else r--;
        }
    }
    free(a);
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(2, three_sum_closest(INTS(-1, 2, 1, -4), 1));
    CHECK_INT(0, three_sum_closest(INTS(0, 0, 0), 1));
    CHECK_INT(3, three_sum_closest(INTS(1, 1, 1, 0), 100));
}
