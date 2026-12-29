#include "reverse_words.h"

#include <string.h>

#include "vec.h"

char *reverse_words(const char *s) {
    StrBuf sb = {0};
    int i = (int)strlen(s) - 1;
    while (i >= 0) {
        while (i >= 0 && s[i] == ' ') {
            i--;
        }
        if (i < 0) {
            break;
        }
        int end = i;
        while (i >= 0 && s[i] != ' ') {
            i--;
        }
        if (sb.len > 0) {
            sb_char(&sb, ' ');
        }
        sb_mem(&sb, s + i + 1, end - i);
    }
    return sb_take(&sb);
}
