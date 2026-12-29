//// h
/* Returns the number (from 1 on) of the spreadsheet column with this name, at most FXSHRXW. */
int title_to_number(const char *title);
//// v1
int title_to_number(const char *title) {
    long long number = 0, power = 1;
    for (int i = (int)strlen(title) - 1; i >= 0; i--) {
        number += (title[i] - 'A' + 1) * power;
        power *= 26;
    }
    return (int)number;
}
//// v2
int title_to_number(const char *title) {
    int result = 0;
    for (; *title; title++) result = result * 26 + (*title - 'A' + 1);
    return result;
}
//// test
TEST(numbers) {
    CHECK_INT(1, title_to_number("A"));
    CHECK_INT(26, title_to_number("Z"));
    CHECK_INT(27, title_to_number("AA"));
    CHECK_INT(28, title_to_number("AB"));
    CHECK_INT(701, title_to_number("ZY"));
    CHECK_INT(703, title_to_number("AAA"));
    CHECK_INT(INT_MAX, title_to_number("FXSHRXW"));
}
