#include "special_binary_string.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

static int cmp_descending(const void *a, const void *b) { return strcmp(*(char *const *)b, *(char *const *)a); }

/* Returns the largest string for the part from begin up to, but not including, end. */
static char *largest(const char *begin, const char *end) {
    StrVec blocks = {0};
    int open = 0;
    for (const char *c = begin, *start = begin; c < end; c++) {
        open += *c == '1' ? 1 : -1;
        if (open > 0) continue;
        char *inside = largest(start + 1, c);
        StrBuf block = {0};
        sb_char(&block, '1');
        sb_str(&block, inside);
        sb_char(&block, '0');
        strvec_push(&blocks, sb_take(&block));
        free(inside);
        start = c + 1;
    }
    if (blocks.len > 1) qsort(blocks.data, (size_t)blocks.len, sizeof *blocks.data, cmp_descending);
    StrBuf out = {0};
    for (int i = 0; i < blocks.len; i++) sb_str(&out, blocks.data[i]);
    strvec_free(&blocks);
    return sb_take(&out);
}

char *make_largest_special(const char *s) { return largest(s, s + strlen(s)); }
