#include "text_justification.h"

#include <string.h>

#include "vec.h"

static void pad(StrBuf *sb, int spaces) {
    while (spaces-- > 0) sb_char(sb, ' ');
}

StrVec full_justify(char *const *words, int n, int max_width) {
    StrVec lines = {0};
    int i = 0;
    while (i < n) {
        int j = i, letters = 0;
        while (j < n && letters + (int)strlen(words[j]) + (j - i) <= max_width) {
            letters += (int)strlen(words[j]);
            j++;
        }
        StrBuf sb = {0};
        int gaps = j - i - 1;
        if (j == n || gaps == 0) {
            for (int k = i; k < j; k++) {
                if (k > i) sb_char(&sb, ' ');
                sb_str(&sb, words[k]);
            }
            pad(&sb, max_width - sb.len);
        } else {
            int spaces = max_width - letters;
            for (int k = i; k < j; k++) {
                sb_str(&sb, words[k]);
                if (k < j - 1) {
                    pad(&sb, spaces / gaps + (k - i < spaces % gaps));
                }
            }
        }
        strvec_push(&lines, sb_take(&sb));
        i = j;
    }
    return lines;
}
