//// h
/*
 * Twice, independently, all copies of one digit of num are replaced by another one (or the same). The results may not begin
 * with 0. Returns the largest possible difference between them.
 */
int max_diff(int num);
//// v1
int max_diff(int num) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", num);
    int high = num, low = num;
    for (char x = '0'; x <= '9'; x++) {
        for (char y = '0'; y <= '9'; y++) {
            char changed[12];
            strcpy(changed, digits);
            for (char *c = changed; *c; c++) {
                if (*c == x) *c = y;
            }
            if (changed[0] == '0') continue;
            high = imax(high, atoi(changed));
            low = imin(low, atoi(changed));
        }
    }
    return high - low;
}
//// v2
/* Returns the number after replacing the digit from, which may also be '\0' for no change. */
static int replaced(const char *digits, char from, char to) {
    int value = 0;
    for (; *digits; digits++) value = 10 * value + (*digits == from ? to : *digits) - '0';
    return value;
}

int max_diff(int num) {
    char digits[12];
    snprintf(digits, sizeof digits, "%d", num);
    int high = replaced(digits, digits[strspn(digits, "9")], '9'); /* the first digit that is not 9 */
    if (digits[0] != '1') return high - replaced(digits, digits[0], '1');
    return high - replaced(digits, digits[strspn(digits, "01")], '0');
}
//// test
TEST(examples) {
    CHECK_INT(888, max_diff(555));
    CHECK_INT(8, max_diff(9));
    CHECK_INT(820000, max_diff(123456));
    CHECK_INT(80000, max_diff(10000));
    CHECK_INT(8700, max_diff(9288));
}
