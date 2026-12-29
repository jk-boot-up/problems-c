#include "integer_to_roman.h"

#include "vec.h"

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
