#include "break_palindrome.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

static bool is_palindrome(const char *s) {
    for (int i = 0, j = (int)strlen(s) - 1; i < j; i++, j--) {
        if (s[i] != s[j]) return false;
    }
    return true;
}

char *break_palindrome(const char *palindrome) {
    char *best = copy_str(""), *text = copy_str(palindrome);
    for (int i = 0; text[i]; i++) {
        for (char c = 'a'; c <= 'b'; c++) {
            text[i] = c;
            if (is_palindrome(text) || (*best && strcmp(text, best) >= 0)) continue;
            free(best);
            best = copy_str(text);
        }
        text[i] = palindrome[i];
    }
    free(text);
    return best;
}
