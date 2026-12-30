//// h
/* Row i of a staircase has i coins. Returns the number of complete rows that n coins give (n >= 1). */
int arrange_coins(int n);
//// v1
int arrange_coins(int n) {
    int row = 0;
    while (n > row) n -= ++row;
    return row;
}
//// v2
int arrange_coins(int n) {
    long long lo = 1, hi = n;
    while (lo < hi) {
        long long mid = lo + (hi - lo + 1) / 2;
        if (mid * (mid + 1) / 2 <= n) lo = mid; else hi = mid - 1;
    }
    return (int)lo;
}
//// v3
int arrange_coins(int n) {
    return (int)((sqrt(8.0 * n + 1) - 1) / 2);
}
//// test
TEST(examples) {
    CHECK_INT(2, arrange_coins(5));
    CHECK_INT(3, arrange_coins(8));
    CHECK_INT(1, arrange_coins(1));
    CHECK_INT(65535, arrange_coins(2147483647));
    CHECK_INT(4, arrange_coins(10));
}
