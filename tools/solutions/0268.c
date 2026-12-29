//// h
/* nums holds n different numbers from 0 to n. Returns the one that is missing. */
int missing_number(const int *nums, int n);
//// v1
int missing_number(const int *nums, int n) {
    int sum = n * (n + 1) / 2;
    for (int i = 0; i < n; i++) sum -= nums[i];
    return sum;
}
//// v2
int missing_number(const int *nums, int n) {
    int x = n;
    for (int i = 0; i < n; i++) x ^= i ^ nums[i];
    return x;
}
//// test
TEST(examples) {
    CHECK_INT(2, missing_number(INTS(3, 0, 1)));
    CHECK_INT(2, missing_number(INTS(0, 1)));
    CHECK_INT(8, missing_number(INTS(9, 6, 4, 2, 3, 5, 7, 0, 1)));
}

TEST(zero_missing) {
    CHECK_INT(0, missing_number(INTS(1)));
}
