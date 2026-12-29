//// h
/* Replaces num >= 0 by the sum of its digits until one digit is left, and returns it. */
int add_digits(int num);
//// v1
int add_digits(int num) {
    while (num >= 10) {
        int sum = 0;
        for (int n = num; n > 0; n /= 10) sum += n % 10;
        num = sum;
    }
    return num;
}
//// v2
int add_digits(int num) {
    return num == 0 ? 0 : 1 + (num - 1) % 9;
}
//// test
TEST(roots) {
    CHECK_INT(2, add_digits(38));
    CHECK_INT(0, add_digits(0));
    CHECK_INT(9, add_digits(9));
    CHECK_INT(1, add_digits(10));
    CHECK_INT(9, add_digits(18));
    CHECK_INT(1, add_digits(19));
    CHECK_INT(1, add_digits(INT_MAX));
}
