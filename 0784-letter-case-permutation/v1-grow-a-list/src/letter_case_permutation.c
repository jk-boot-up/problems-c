#include "letter_case_permutation.h"

#include <ctype.h>

#include "util.h"
#include "vec.h"

StrVec letter_case_permutation(const char *s) {
    StrVec out = {0};
    strvec_push(&out, copy_str(""));
    for (; *s; s++) {
        unsigned char c = (unsigned char)*s;
        char ends[] = {(char)tolower(c), (char)toupper(c)};
        StrVec next = {0};
        for (int i = 0; i < out.len; i++) {
            for (int k = 0; k < (isalpha(c) ? 2 : 1); k++) {
                StrBuf text = {0};
                sb_str(&text, out.data[i]);
                sb_char(&text, ends[k]);
                strvec_push(&next, sb_take(&text));
            }
        }
        strvec_free(&out);
        out = next;
    }
    return out;
}
