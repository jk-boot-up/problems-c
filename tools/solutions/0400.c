//// h
/* Returns the n-th digit (from 1) of the endless row 123456789101112... */
int find_nth_digit(int n);
//// v1
int find_nth_digit(int n) {
    int number = 1, digits = 1;
    for (long long limit = 10; n > digits; number++) { /* limit: first number with more digits */
        n -= digits;
        if (number + 1 == limit) {
            limit *= 10;
            digits++;
        }
    }
    char text[12];
    snprintf(text, sizeof text, "%d", number);
    return text[n - 1] - '0';
}
//// v2
int find_nth_digit(int n) {
    long long rest = n, first = 1; /* first: smallest number with so many digits */
    int digits = 1;
    while (rest > 9 * first * digits) {
        rest -= 9 * first * digits;
        first *= 10;
        digits++;
    }
    char text[24];
    snprintf(text, sizeof text, "%lld", first + (rest - 1) / digits);
    return text[(rest - 1) % digits] - '0';
}
//// test
TEST(examples) {
    CHECK_INT(3, find_nth_digit(3));
    CHECK_INT(0, find_nth_digit(11));
    CHECK_INT(9, find_nth_digit(9));
    CHECK_INT(1, find_nth_digit(1000000));
    CHECK_INT(2, find_nth_digit(2147483647));
}
