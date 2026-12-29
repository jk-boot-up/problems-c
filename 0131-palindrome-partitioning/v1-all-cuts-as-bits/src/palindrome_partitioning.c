#include "palindrome_partitioning.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "vec.h"

static bool is_palindrome(const char *s, int l, int r) {
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

StrVec partition(const char *s) {
    int gaps = (int)strlen(s) - 1;
    StrVec out = {0};
    for (int cuts = (1 << gaps) - 1; cuts >= 0; cuts--) {
        StrBuf parts = {0};
        bool good = true;
        for (int i = 0, start = 0; i <= gaps && good; i++) {
            sb_char(&parts, s[i]);
            bool cut = i < gaps && (cuts >> (gaps - 1 - i) & 1);
            if (i < gaps && !cut) continue;
            good = is_palindrome(s, start, i);
            start = i + 1;
            if (cut) sb_char(&parts, '|');
        }
        char *text = sb_take(&parts);
        if (good) strvec_push(&out, text);
        else free(text);
    }
    return out;
}
