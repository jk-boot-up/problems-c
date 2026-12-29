#include "split_message.h"

#include <stdio.h>
#include <string.h>

#include "util.h"
#include "vec.h"

StrVec split_message(const char *message, int limit) {
    int n = (int)strlen(message);
    for (int parts = 1; parts <= n; parts++) {
        StrVec out = {0};
        int from = 0;
        for (int i = 1; i <= parts; i++) {
            char suffix[32];
            int space = limit - snprintf(suffix, sizeof suffix, "<%d/%d>", i, parts);
            if (space <= 0) {
                strvec_free(&out);
                return (StrVec){0};
            }
            int length = imin(n - from, space);
            StrBuf part = {0};
            sb_mem(&part, message + from, length);
            sb_str(&part, suffix);
            strvec_push(&out, sb_take(&part));
            from += length;
        }
        if (from == n) return out;
        strvec_free(&out);
    }
    return (StrVec){0};
}
