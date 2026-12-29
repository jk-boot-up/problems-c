#include "valid_palindrome_ii.h"

#include <stdbool.h>
#include <string.h>

static bool is_palindrome(const char *s, int l, int r) {
    while (l < r) {
        if (s[l++] != s[r--]) return false;
    }
    return true;
}

bool valid_palindrome(const char *s) {
    for (int l = 0, r = (int)strlen(s) - 1; l < r; l++, r--) {
        if (s[l] != s[r]) return is_palindrome(s, l + 1, r) || is_palindrome(s, l, r - 1);
    }
    return true;
}
