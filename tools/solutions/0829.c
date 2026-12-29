//// h
/* Returns in how many ways n is a sum of one or more consecutive positive numbers. */
int consecutive_numbers_sum(int n);
//// v1
int consecutive_numbers_sum(int n) {
    int ways = 0;
    for (int k = 1, rest = n; rest > 0; rest -= k++) ways += rest % k == 0;
    return ways;
}
//// v2
int consecutive_numbers_sum(int n) {
    int ways = 1;
    while (n % 2 == 0) n /= 2;
    for (int p = 3; p * p <= n; p += 2) {
        int exponent = 0;
        for (; n % p == 0; n /= p) exponent++;
        ways *= exponent + 1;
    }
    return n > 1 ? ways * 2 : ways;
}
//// test
TEST(examples) {
    CHECK_INT(2, consecutive_numbers_sum(5));
    CHECK_INT(3, consecutive_numbers_sum(9));
    CHECK_INT(4, consecutive_numbers_sum(15));
    CHECK_INT(1, consecutive_numbers_sum(16));
    CHECK_INT(6, consecutive_numbers_sum(90));
}
