//// h
/* Returns how often the digit 1 occurs in all numbers from 0 to n. */
int count_digit_one(int n);
//// v1
int count_digit_one(int n) {
    int count = 0;
    for (int i = 1; i <= n; i++) {
        for (int x = i; x > 0; x /= 10) count += x % 10 == 1;
    }
    return count;
}
//// v2
int count_digit_one(int n) {
    long long count = 0;
    for (long long p = 1; p <= n; p *= 10) { /* the ones at the place with this value */
        long long high = n / (10 * p), digit = n / p % 10, low = n % p;
        count += high * p;
        if (digit > 1) count += p;
        if (digit == 1) count += low + 1;
    }
    return (int)count;
}
//// test
TEST(examples) {
    CHECK_INT(6, count_digit_one(13));
    CHECK_INT(0, count_digit_one(0));
    CHECK_INT(1, count_digit_one(1));
    CHECK_INT(301, count_digit_one(1000));
    CHECK_INT(600001, count_digit_one(1000000));
}
