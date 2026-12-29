#include "common_characters.h"

#include <limits.h>

#include "util.h"
#include "vec.h"

char *common_chars(char *const *words, int n) {
    int common[26];
    for (int i = 0; i < 26; i++) common[i] = INT_MAX;
    for (int w = 0; w < n; w++) {
        int count[26] = {0};
        for (const char *c = words[w]; *c; c++) count[*c - 'a']++;
        for (int i = 0; i < 26; i++) common[i] = imin(common[i], count[i]);
    }
    StrBuf out = {0};
    for (int i = 0; i < 26; i++) {
        for (int k = 0; k < common[i]; k++) sb_char(&out, (char)('a' + i));
    }
    return sb_take(&out);
}
