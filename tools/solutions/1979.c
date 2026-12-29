//// h
/* Returns the greatest common divisor of the smallest and the largest number. */
int find_gcd(const int *nums, int n);
//// v1
int find_gcd(const int *nums, int n) {
    int min = nums[0], max = nums[0];
    for (int i = 1; i < n; i++) {
        min = imin(min, nums[i]);
        max = imax(max, nums[i]);
    }
    int divisor = min;
    while (min % divisor != 0 || max % divisor != 0) divisor--;
    return divisor;
}
//// v2
int find_gcd(const int *nums, int n) {
    int min = nums[0], max = nums[0];
    for (int i = 1; i < n; i++) {
        min = imin(min, nums[i]);
        max = imax(max, nums[i]);
    }
    while (min > 0) {
        int rest = max % min;
        max = min;
        min = rest;
    }
    return max;
}
//// test
TEST(examples) {
    CHECK_INT(2, find_gcd(INTS(2, 5, 6, 9, 10)));
    CHECK_INT(1, find_gcd(INTS(7, 5, 6, 8, 3)));
    CHECK_INT(3, find_gcd(INTS(3, 3)));
}
