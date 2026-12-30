#include "happy_string.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

/* Completes the text, which has length letters; left counts down to the wanted string. */
static bool build(char *out, int length, int n, int *left) {
    if (length == n) return --*left == 0;
    for (char c = 'a'; c <= 'c'; c++) {
        if (length > 0 && out[length - 1] == c) continue;
        out[length] = c;
        if (build(out, length + 1, n, left)) return true;
    }
    return false;
}

char *get_happy_string(int n, int k) {
    char *out = xcalloc((size_t)n + 1, 1);
    if (!build(out, 0, n, &k)) out[0] = '\0';
    return out;
}
