#include "decode_string.h"

#include <stdlib.h>

#include "vec.h"

/* Decodes up to the end or the next ']' and moves s there. */
static char *decode(const char **s) {
    StrBuf out = {0};
    while (**s && **s != ']') {
        if (**s < '0' || **s > '9') {
            sb_char(&out, *(*s)++);
            continue;
        }
        int count = 0;
        while (**s != '[') count = 10 * count + *(*s)++ - '0';
        ++*s; /* [ */
        char *inner = decode(s);
        ++*s; /* ] */
        while (count-- > 0) sb_str(&out, inner);
        free(inner);
    }
    return sb_take(&out);
}

char *decode_string(const char *s) {
    return decode(&s);
}
