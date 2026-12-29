#include "merge_strings_alternately.h"

#include <string.h>

#include "util.h"
#include "vec.h"

char *merge_alternately(const char *word1, const char *word2) {
    int m = (int)strlen(word1), n = (int)strlen(word2);
    StrBuf out = {0};
    for (int i = 0; i < imax(m, n); i++) {
        if (i < m) sb_char(&out, word1[i]);
        if (i < n) sb_char(&out, word2[i]);
    }
    return sb_take(&out);
}
