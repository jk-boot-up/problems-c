//// h
/* Returns the largest product of three of the n >= 3 numbers (-1,000 to 1,000). */
int maximum_product(const int *nums, int n);
//// v1
int maximum_product(const int *nums, int n) {
    int best = INT_MIN;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            for (int k = j + 1; k < n; k++) best = imax(best, nums[i] * nums[j] * nums[k]);
        }
    }
    return best;
}
//// v2
int maximum_product(const int *nums, int n) {
    int *a = copy_ints(nums, n);
    sort_ints(a, n);
    int best = imax(a[n - 1] * a[n - 2] * a[n - 3], a[0] * a[1] * a[n - 1]);
    free(a);
    return best;
}
//// v3
int maximum_product(const int *nums, int n) {
    int max1 = INT_MIN, max2 = INT_MIN, max3 = INT_MIN, min1 = INT_MAX, min2 = INT_MAX;
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        if (x > max1) {
            max3 = max2;
            max2 = max1;
            max1 = x;
        } else if (x > max2) {
            max3 = max2;
            max2 = x;
        } else if (x > max3) {
            max3 = x;
        }
        if (x < min1) {
            min2 = min1;
            min1 = x;
        } else if (x < min2) {
            min2 = x;
        }
    }
    return imax(max1 * max2 * max3, min1 * min2 * max1);
}
//// test
TEST(examples) {
    CHECK_INT(6, maximum_product(INTS(1, 2, 3)));
    CHECK_INT(24, maximum_product(INTS(1, 2, 3, 4)));
    CHECK_INT(-6, maximum_product(INTS(-1, -2, -3)));
    CHECK_INT(300, maximum_product(INTS(-10, -10, 1, 3, 2)));
}
