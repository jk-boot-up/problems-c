#include "remove_outer_parentheses.h"

#include "vec.h"

char *remove_outer_parentheses(const char *s) {
    StrBuf out = {0};
    int depth = 0;
    for (; *s; s++) {
        if (*s == ')') depth--;
        if (depth > 0) sb_char(&out, *s);
        if (*s == '(') depth++;
    }
    return sb_take(&out);
}
