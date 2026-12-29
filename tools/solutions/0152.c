//// h
/* Returns the largest product of a non-empty subarray. */
int max_product(const int *nums, int n);
//// v1
int max_product(const int *nums, int n) {
    int best = nums[0];
    for (int start = 0; start < n; start++) {
        int product = 1;
        for (int end = start; end < n; end++) {
            product *= nums[end];
            best = imax(best, product);
        }
    }
    return best;
}
//// v2
int max_product(const int *nums, int n) {
    int hi = nums[0], lo = nums[0], best = nums[0];
    for (int i = 1; i < n; i++) {
        int x = nums[i];
        if (x < 0) swap_int(&hi, &lo); /* a negative factor turns the largest into the smallest */
        hi = imax(x, hi * x);
        lo = imin(x, lo * x);
        best = imax(best, hi);
    }
    return best;
}
//// test
TEST(examples) {
    CHECK_INT(6, max_product(INTS(2, 3, -2, 4)));
    CHECK_INT(0, max_product(INTS(-2, 0, -1)));
    CHECK_INT(24, max_product(INTS(-2, 3, -4)));
}

TEST(single) {
    CHECK_INT(-3, max_product(INTS(-3)));
}
