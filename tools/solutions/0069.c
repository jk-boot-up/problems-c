//// h
/* Returns the square root of x (x >= 0), rounded down. */
int my_sqrt(int x);
//// v1
int my_sqrt(int x) {
    long long lo = 0, hi = x;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid - 1;
    }
    return (int)lo;
}
//// v2
int my_sqrt(int x) {
    long long r = x;
    while (r * r > x) {
        r = (r + x / r) / 2;
    }
    return (int)r;
}
//// test
TEST(roots) {
    CHECK_INT(0, my_sqrt(0));
    CHECK_INT(1, my_sqrt(1));
    CHECK_INT(2, my_sqrt(4));
    CHECK_INT(2, my_sqrt(8));
    CHECK_INT(3, my_sqrt(15));
    CHECK_INT(4, my_sqrt(16));
    CHECK_INT(46339, my_sqrt(2147395599));
    CHECK_INT(46340, my_sqrt(2147483647));
}
