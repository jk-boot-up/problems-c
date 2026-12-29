#include "merge_strings_alternately.h"

#include "vec.h"

char *merge_alternately(const char *word1, const char *word2) {
    StrBuf out = {0};
    while (*word1 || *word2) {
        if (*word1) sb_char(&out, *word1++);
        if (*word2) sb_char(&out, *word2++);
    }
    return sb_take(&out);
}
