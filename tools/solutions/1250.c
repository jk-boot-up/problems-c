//// h
/*
 * Returns whether some of the n positive numbers, each multiplied by an integer, can have the sum 1.
 */
bool is_good_array(const int *nums, int n);
//// v1
static bool divides_all(const int *nums, int n, int d) {
    for (int i = 0; i < n; i++) {
        if (nums[i] % d != 0) return false;
    }
    return true;
}

bool is_good_array(const int *nums, int n) {
    int first = nums[0];
    if (first == 1) return true;
    if (divides_all(nums, n, first)) return false;
    for (int d = 2; (long long)d * d <= first; d++) {
        if (first % d == 0 && (divides_all(nums, n, d) || divides_all(nums, n, first / d))) return false;
    }
    return true;
}
//// v2
bool is_good_array(const int *nums, int n) {
    int gcd = 0;
    for (int i = 0; i < n && gcd != 1; i++) {
        for (int x = nums[i]; x > 0;) {
            int rest = gcd % x;
            gcd = x;
            x = rest;
        }
    }
    return gcd == 1;
}
//// test
TEST(examples) {
    CHECK(is_good_array(INTS(12, 5, 7, 23)));
    CHECK(is_good_array(INTS(29, 6, 10)));
    CHECK(!is_good_array(INTS(3, 6)));
    CHECK(is_good_array(INTS(1)));
    CHECK(is_good_array(INTS(6, 10, 15)));
}
