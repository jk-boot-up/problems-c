#include "integer_to_roman.h"

#include "vec.h"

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
