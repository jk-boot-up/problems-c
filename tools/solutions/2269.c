//// h
/* Returns how many substrings of k digits of num are numbers that divide num. They may have leading zeros. */
int divisor_substrings(int num, int k);
//// v1
int divisor_substrings(int num, int k) {
    char digits[12], part[12];
    int length = snprintf(digits, sizeof digits, "%d", num), beauty = 0;
    for (int i = 0; i + k <= length; i++) {
        snprintf(part, sizeof part, "%.*s", k, digits + i);
        long long value = strtoll(part, NULL, 10);
        beauty += value != 0 && num % value == 0;
    }
    return beauty;
}
//// v2
int divisor_substrings(int num, int k) {
    long long size = 1, rest = num;
    while (k-- > 0) size *= 10;
    int beauty = 0;
    while (true) {
        long long part = rest % size;
        beauty += part > 0 && num % part == 0;
        if (rest < size) return beauty;
        rest /= 10;
    }
}
//// sub
`parseInt` ignores leading zeros. => `strtoll` with base 10 ignores leading zeros.
//// test
TEST(examples) {
    CHECK_INT(2, divisor_substrings(240, 2));
    CHECK_INT(2, divisor_substrings(430043, 2));
    CHECK_INT(1, divisor_substrings(7, 1));
    CHECK_INT(1, divisor_substrings(1000000000, 10));
}
