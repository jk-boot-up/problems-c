#include "clear_digits.h"

#include <ctype.h>

#include "vec.h"

char *clear_digits(const char *s) {
    StrBuf letters = {0};
    for (; *s; s++) {
        if (isdigit((unsigned char)*s)) letters.len--;
        else sb_char(&letters, *s);
    }
    return sb_take(&letters);
}
