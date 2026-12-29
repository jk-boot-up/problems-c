#include "string_compression.h"

#include <stdlib.h>
#include <string.h>

#include "vec.h"

int compress(char *chars, int n) {
    StrBuf out = {0};
    int run = 0;
    for (int i = 0; i < n; i++) {
        run++;
        if (i + 1 < n && chars[i + 1] == chars[i]) continue;
        sb_char(&out, chars[i]);
        if (run > 1) sb_int(&out, run);
        run = 0;
    }
    int length = out.len;
    memcpy(chars, out.data, (size_t)length);
    free(out.data);
    return length;
}
