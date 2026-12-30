#include "reverse_only_letters.h"

#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "vec.h"

char *reverse_only_letters(const char *s) {
    char *letters = xmalloc(strlen(s) + 1); /* a stack */
    int size = 0;
    for (const char *c = s; *c; c++) {
        if (isalpha((unsigned char)*c)) letters[size++] = *c;
    }
    StrBuf out = {0};
    for (const char *c = s; *c; c++) sb_char(&out, isalpha((unsigned char)*c) ? letters[--size] : *c);
    free(letters);
    return sb_take(&out);
}
