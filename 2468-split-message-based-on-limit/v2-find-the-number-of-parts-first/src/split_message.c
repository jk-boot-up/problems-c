#include "split_message.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"
#include "vec.h"

StrVec split_message(const char *message, int limit) {
    int n = (int)strlen(message), parts = 0, digits = 0; /* digits of all numbers 1 to parts */
    StrVec out = {0};
    for (int space = 0; space < n;) {
        parts++;
        int length = snprintf(NULL, 0, "%d", parts);
        digits += length;
        if (3 + 2 * length >= limit) return out;
        space = parts * (limit - 3 - length) - digits;
    }
    for (int i = 1, from = 0; i <= parts; i++) {
        char suffix[32];
        int length = imin(n - from, limit - snprintf(suffix, sizeof suffix, "<%d/%d>", i, parts));
        StrBuf part = {0};
        sb_mem(&part, message + from, length);
        sb_str(&part, suffix);
        strvec_push(&out, sb_take(&part));
        from += length;
    }
    return out;
}
