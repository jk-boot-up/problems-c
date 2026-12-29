#include "count_and_say.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

char *count_and_say(int n) {
    if (n == 1) return copy_str("1");
    char *before = count_and_say(n - 1);
    StrBuf out = {0};
    for (const char *s = before; *s;) {
        char digit[] = {*s, '\0'};
        int run = (int)strspn(s, digit); /* length of the beginning that consists only of this digit */
        sb_int(&out, run);
        sb_char(&out, *s);
        s += run;
    }
    free(before);
    return sb_take(&out);
}
