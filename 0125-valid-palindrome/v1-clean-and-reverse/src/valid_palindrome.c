#include "valid_palindrome.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool is_palindrome(const char *s) {
    int n = 0;
    char *clean = xmalloc(strlen(s) + 1), *reversed = xmalloc(strlen(s) + 1);
    for (; *s; s++) {
        if (isalnum((unsigned char)*s)) clean[n++] = (char)tolower((unsigned char)*s);
    }
    for (int i = 0; i < n; i++) reversed[i] = clean[n - 1 - i];
    bool same = memcmp(clean, reversed, (size_t)n) == 0;
    free(clean);
    free(reversed);
    return same;
}
