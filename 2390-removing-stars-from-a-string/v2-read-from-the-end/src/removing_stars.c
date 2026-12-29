#include "removing_stars.h"

#include <string.h>

#include "vec.h"

char *remove_stars(const char *s) {
    StrBuf out = {0};
    int stars = 0; /* stars that still have to remove a letter */
    for (int i = (int)strlen(s) - 1; i >= 0; i--) {
        if (s[i] == '*') stars++;
        else if (stars > 0) stars--;
        else sb_char(&out, s[i]);
    }
    for (int l = 0, r = out.len - 1; l < r; l++, r--) {
        char t = out.data[l];
        out.data[l] = out.data[r];
        out.data[r] = t;
    }
    return sb_take(&out);
}
