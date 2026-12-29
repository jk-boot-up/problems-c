//// h
/* Returns num (1 to 3999) as a Roman numeral. The caller frees it. */
char *int_to_roman(int num);
//// v1
static const char *const THOUSANDS[] = {"", "M", "MM", "MMM"};
static const char *const HUNDREDS[] = {"", "C", "CC", "CCC", "CD", "D", "DC", "DCC", "DCCC", "CM"};
static const char *const TENS[] = {"", "X", "XX", "XXX", "XL", "L", "LX", "LXX", "LXXX", "XC"};
static const char *const ONES[] = {"", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX"};

char *int_to_roman(int num) {
    StrBuf sb = {0};
    sb_str(&sb, THOUSANDS[num / 1000]);
    sb_str(&sb, HUNDREDS[num / 100 % 10]);
    sb_str(&sb, TENS[num / 10 % 10]);
    sb_str(&sb, ONES[num % 10]);
    return sb_take(&sb);
}
//// v2
static const int VALUES[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
static const char *const SYMBOLS[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};

char *int_to_roman(int num) {
    StrBuf sb = {0};
    for (int i = 0; num > 0; i++) {
        while (num >= VALUES[i]) {
            sb_str(&sb, SYMBOLS[i]);
            num -= VALUES[i];
        }
    }
    return sb_take(&sb);
}
//// test
TEST(converts) {
    CHECK_STR_FREE("MMMDCCXLIX", int_to_roman(3749));
    CHECK_STR_FREE("LVIII", int_to_roman(58));
    CHECK_STR_FREE("MCMXCIV", int_to_roman(1994));
    CHECK_STR_FREE("IV", int_to_roman(4));
    CHECK_STR_FREE("MMMCMXCIX", int_to_roman(3999));
    CHECK_STR_FREE("I", int_to_roman(1));
}
