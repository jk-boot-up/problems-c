//// h
/* Returns the number in base 16 with small letters; negative numbers in two's complement. The caller frees it. */
char *to_hex(int num);
//// v1
char *to_hex(int num) {
    long long value = num < 0 ? num + (1LL << 32) : num;
    char digits[9] = "";
    int from = 8; /* the digits are written from the end */
    do {
        int digit = (int)(value % 16);
        digits[--from] = (char)(digit < 10 ? '0' + digit : 'a' + digit - 10);
        value /= 16;
    } while (value > 0);
    return copy_str(digits + from);
}
//// v2
char *to_hex(int num) {
    char digits[9] = "";
    int from = 8; /* the digits are written from the end */
    unsigned bits = (unsigned)num;
    do digits[--from] = "0123456789abcdef"[bits & 15]; while ((bits >>= 4) != 0);
    return copy_str(digits + from);
}
//// sub
and `>>>` moves the number to the right and fills with zeros, also for negative numbers. => and `>>` moves the number to the right. As an `unsigned` value, it is filled with zeros, also for negative numbers.
//// test
TEST(examples) {
    CHECK_STR_FREE("1a", to_hex(26));
    CHECK_STR_FREE("ffffffff", to_hex(-1));
    CHECK_STR_FREE("0", to_hex(0));
    CHECK_STR_FREE("80000000", to_hex(INT_MIN));
}
