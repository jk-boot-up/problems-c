#include "valid_palindrome_ii.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

static bool is_palindrome(const char *text, int n) {
    for (int l = 0, r = n - 1; l < r; l++, r--) {
        if (text[l] != text[r]) return false;
    }
    return true;
}

bool valid_palindrome(const char *s) {
    int n = (int)strlen(s);
    if (is_palindrome(s, n)) return true;
    char *shorter = xmalloc((size_t)n);
    bool found = false;
    for (int i = 0; i < n && !found; i++) { /* leave out the letter at i */
        memcpy(shorter, s, (size_t)i);
        memcpy(shorter + i, s + i + 1, (size_t)(n - 1 - i));
        found = is_palindrome(shorter, n - 1);
    }
    free(shorter);
    return found;
}
