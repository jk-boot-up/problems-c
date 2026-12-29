#include "make_string_great.h"

#include <stdlib.h>

#include "vec.h"

char *make_good(const char *s) {
    StrBuf stack = {0};
    for (; *s; s++) {
        if (stack.len > 0 && abs(stack.data[stack.len - 1] - *s) == 'a' - 'A') stack.len--;
        else sb_char(&stack, *s);
    }
    return sb_take(&stack);
}
