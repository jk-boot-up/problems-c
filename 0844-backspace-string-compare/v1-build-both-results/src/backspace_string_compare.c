#include "backspace_string_compare.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "vec.h"

static char *typed(const char *text) {
    StrBuf out = {0};
    for (; *text; text++) {
        if (*text != '#') sb_char(&out, *text);
        else if (out.len > 0) out.len--;
    }
    return sb_take(&out);
}

bool backspace_compare(const char *s, const char *t) {
    char *a = typed(s), *b = typed(t);
    bool same = strcmp(a, b) == 0;
    free(a);
    free(b);
    return same;
}
