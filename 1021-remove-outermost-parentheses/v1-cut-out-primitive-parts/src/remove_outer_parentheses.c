#include "remove_outer_parentheses.h"

#include "vec.h"

char *remove_outer_parentheses(const char *s) {
    StrBuf out = {0};
    for (int from = 0, i = 0, balance = 0; s[i]; i++) {
        balance += s[i] == '(' ? 1 : -1;
        if (balance > 0) continue;
        sb_mem(&out, s + from + 1, i - from - 1);
        from = i + 1;
    }
    return sb_take(&out);
}
