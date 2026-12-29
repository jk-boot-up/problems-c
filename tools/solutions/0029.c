//// h
/* Returns dividend / divisor without its fraction, computed without *, / and %. The result is at most INT_MAX. */
int divide(int dividend, int divisor);
//// v1
int divide(int dividend, int divisor) {
    if (dividend == INT_MIN && divisor == -1) return INT_MAX;
    bool negative = (dividend < 0) != (divisor < 0);
    int a = dividend > 0 ? -dividend : dividend, b = divisor > 0 ? -divisor : divisor;
    int quotient = 0; /* all four numbers are <= 0, because -2^31 fits into an int, but 2^31 does not */
    while (a <= b) {
        int chunk = b, multiple = -1;
        while (chunk >= INT_MIN / 2 && a <= chunk + chunk) {
            chunk += chunk;
            multiple += multiple;
        }
        a -= chunk;
        quotient += multiple;
    }
    return negative ? quotient : -quotient;
}
//// v2
int divide(int dividend, int divisor) {
    long long rest = llabs((long long)dividend), d = llabs((long long)divisor), quotient = 0;
    for (int i = 31; i >= 0; i--) {
        if (d << i > rest) continue;
        rest -= d << i;
        quotient |= 1LL << i;
    }
    if ((dividend < 0) != (divisor < 0)) quotient = -quotient;
    return (int)lmin(quotient, INT_MAX);
}
//// test
TEST(divides) {
    CHECK_INT(3, divide(10, 3));
    CHECK_INT(-2, divide(7, -3));
    CHECK_INT(INT_MAX, divide(INT_MIN, -1));
    CHECK_INT(INT_MIN, divide(INT_MIN, 1));
    CHECK_INT(1, divide(1, 1));
    CHECK_INT(0, divide(0, 5));
    CHECK_INT(1073741823, divide(INT_MAX, 2));
    CHECK_INT(1, divide(INT_MIN, INT_MIN));
}
