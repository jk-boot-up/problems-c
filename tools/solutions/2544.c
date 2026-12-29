//// h
/* Returns the sum of the digits of n > 0 with alternating signs, + for the first digit. */
int alternate_digit_sum(int n);
//// v1
int alternate_digit_sum(int n) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", n);
    int sum = 0, sign = 1;
    for (const char *c = digits; *c; c++) {
        sum += sign * (*c - '0');
        sign = -sign;
    }
    return sum;
}
//// v2
int alternate_digit_sum(int n) {
    int sum = 0;
    for (; n > 0; n /= 10) sum = n % 10 - sum;
    return sum;
}
//// test
TEST(examples) {
    CHECK_INT(4, alternate_digit_sum(521));
    CHECK_INT(1, alternate_digit_sum(111));
    CHECK_INT(0, alternate_digit_sum(886996));
}
