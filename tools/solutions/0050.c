//// h
/* Returns x to the power n. */
double my_pow(double x, int n);
//// v1
static double power(double x, long long e) {
    if (e == 0) return 1;
    double half = power(x, e / 2);
    return e % 2 == 0 ? half * half : half * half * x;
}

double my_pow(double x, int n) {
    long long e = n;
    return e < 0 ? 1 / power(x, -e) : power(x, e);
}
//// v2
double my_pow(double x, int n) {
    long long e = n;
    if (e < 0) {
        x = 1 / x;
        e = -e;
    }
    double result = 1;
    while (e > 0) {
        if (e & 1) result *= x;
        x *= x;
        e >>= 1;
    }
    return result;
}
//// sub
`long e = n` => `long long e = n`
//// test
TEST(examples) {
    CHECK_NEAR(1024.0, my_pow(2.0, 10));
    CHECK_NEAR(9.261, my_pow(2.1, 3));
    CHECK_NEAR(0.25, my_pow(2.0, -2));
}

TEST(extremes) {
    CHECK_NEAR(1.0, my_pow(1.0, INT_MIN));
    CHECK_NEAR(0.0, my_pow(2.0, INT_MIN));
    CHECK_NEAR(1.0, my_pow(5.0, 0));
}
