#include "removing_stars.h"

#include "vec.h"

char *remove_stars(const char *s) {
    StrBuf out = {0};
    for (; *s; s++) {
        if (*s == '*') out.len--;
        else sb_char(&out, *s);
    }
    return sb_take(&out);
}
