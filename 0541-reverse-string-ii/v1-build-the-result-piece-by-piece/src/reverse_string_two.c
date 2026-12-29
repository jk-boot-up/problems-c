#include "reverse_string_two.h"

#include <string.h>

#include "util.h"
#include "vec.h"

char *reverse_str(const char *s, int k) {
    StrBuf out = {0};
    int n = (int)strlen(s);
    for (int from = 0, piece = 0; from < n; from += k, piece++) {
        int length = imin(k, n - from);
        if (piece % 2 == 1) {
            sb_mem(&out, s + from, length);
        } else {
            for (int i = length - 1; i >= 0; i--) sb_char(&out, s[from + i]);
        }
    }
    return sb_take(&out);
}
