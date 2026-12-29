//// h
/* Returns the number of zeros at the end of n!. */
int trailing_zeroes(int n);
//// v1
int trailing_zeroes(int n) {
    int fives = 0;
    for (int i = 5; i <= n; i += 5) {
        for (int x = i; x % 5 == 0; x /= 5) fives++;
    }
    return fives;
}
//// v2
int trailing_zeroes(int n) {
    int count = 0;
    while (n > 0) {
        n /= 5;
        count += n;
    }
    return count;
}
//// test
TEST(counts) {
    CHECK_INT(0, trailing_zeroes(3));
    CHECK_INT(1, trailing_zeroes(5));
    CHECK_INT(0, trailing_zeroes(0));
    CHECK_INT(6, trailing_zeroes(25));
    CHECK_INT(24, trailing_zeroes(100));
    CHECK_INT(2499, trailing_zeroes(10000));
}
