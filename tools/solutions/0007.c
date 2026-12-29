//// h
/* Returns x with its decimal digits in reverse order, or 0 if the result does not fit into an int. */
int reverse(int x);
//// v1
int reverse(int x) {
    char digits[12];
    int n = snprintf(digits, sizeof digits, "%lld", llabs((long long)x));
    for (int l = 0, r = n - 1; l < r; l++, r--) {
        char t = digits[l];
        digits[l] = digits[r];
        digits[r] = t;
    }
    long long value = strtoll(digits, NULL, 10);
    if (x < 0) value = -value;
    return value < INT_MIN || value > INT_MAX ? 0 : (int)value;
}
//// v2
int reverse(int x) {
    int rev = 0;
    while (x != 0) {
        int d = x % 10;
        x /= 10;
        if (rev > INT_MAX / 10 || (rev == INT_MAX / 10 && d > 7)) return 0;
        if (rev < INT_MIN / 10 || (rev == INT_MIN / 10 && d < -8)) return 0;
        rev = rev * 10 + d;
    }
    return rev;
}
//// sub
Java's `%` keeps the sign => In C, `%` keeps the sign
//// test
TEST(reverses) {
    CHECK_INT(321, reverse(123));
    CHECK_INT(-321, reverse(-123));
    CHECK_INT(21, reverse(120));
    CHECK_INT(0, reverse(0));
    CHECK_INT(0, reverse(1534236469));
    CHECK_INT(0, reverse(INT_MIN));
    CHECK_INT(2147483641, reverse(1463847412));
}
