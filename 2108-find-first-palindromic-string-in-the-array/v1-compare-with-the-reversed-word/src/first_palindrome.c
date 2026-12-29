#include "first_palindrome.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

const char *first_palindrome(char *const *words, int n) {
    for (int i = 0; i < n; i++) {
        int length = (int)strlen(words[i]);
        char *reversed = copy_str(words[i]);
        for (int k = 0; k < length; k++) reversed[k] = words[i][length - 1 - k];
        bool same = strcmp(reversed, words[i]) == 0;
        free(reversed);
        if (same) return words[i];
    }
    return "";
}
