#include "backspace_string_compare.h"

#include <stdbool.h>
#include <string.h>

/* Index of the next character (from the right) that survives the backspaces, or -1. */
static int next_valid(const char *s, int i) {
    for (int skip = 0; i >= 0; i--) {
        if (s[i] == '#') skip++;
        else if (skip > 0) skip--;
        else break;
    }
    return i;
}

bool backspace_compare(const char *s, const char *t) {
    int i = (int)strlen(s) - 1, j = (int)strlen(t) - 1;
    while (true) {
        i = next_valid(s, i);
        j = next_valid(t, j);
        if (i < 0 || j < 0) return i < 0 && j < 0;
        if (s[i--] != t[j--]) return false;
    }
}
