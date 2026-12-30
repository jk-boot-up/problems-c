#include "decode_string.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

typedef struct {
    int count;    /* how often the text in the brackets is repeated */
    StrBuf outer; /* the text before the brackets */
} Level;

char *decode_string(const char *s) {
    Level *stack = xmalloc((strlen(s) + 1) * sizeof *stack);
    int size = 0, k = 0;
    StrBuf cur = {0};
    for (; *s; s++) {
        if (*s >= '0' && *s <= '9') {
            k = k * 10 + (*s - '0');
        } else if (*s == '[') {
            stack[size++] = (Level){k, cur};
            cur = (StrBuf){0};
            k = 0;
        } else if (*s == ']') {
            Level level = stack[--size];
            while (level.count-- > 0) sb_mem(&level.outer, cur.data, cur.len);
            free(cur.data);
            cur = level.outer;
        } else {
            sb_char(&cur, *s);
        }
    }
    free(stack);
    return sb_take(&cur);
}
