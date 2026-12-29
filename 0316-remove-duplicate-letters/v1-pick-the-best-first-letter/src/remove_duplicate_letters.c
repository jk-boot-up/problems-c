#include "remove_duplicate_letters.h"

#include <stdlib.h>

#include "util.h"
#include "vec.h"

char *remove_duplicate_letters(const char *s) {
    char *text = copy_str(s);
    StrBuf out = {0};
    while (*text) {
        int left[26] = {0}, best = 0;
        for (const char *c = text; *c; c++) left[*c - 'a']++;
        for (int i = 0; text[i]; i++) {
            if (text[i] < text[best]) best = i;
            if (--left[text[i] - 'a'] == 0) break;
        }
        char letter = text[best], *end = text;
        sb_char(&out, letter);
        for (const char *c = text + best + 1; *c; c++) {
            if (*c != letter) *end++ = *c;
        }
        *end = '\0';
    }
    free(text);
    return sb_take(&out);
}
