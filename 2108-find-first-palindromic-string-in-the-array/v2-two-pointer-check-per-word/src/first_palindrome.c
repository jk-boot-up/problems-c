#include "first_palindrome.h"

#include <stdbool.h>
#include <string.h>

static bool is_palindrome(const char *w) {
    for (int i = 0, j = (int)strlen(w) - 1; i < j; i++, j--) {
        if (w[i] != w[j]) return false;
    }
    return true;
}

const char *first_palindrome(char *const *words, int n) {
    for (int i = 0; i < n; i++) {
        if (is_palindrome(words[i])) return words[i];
    }
    return "";
}
