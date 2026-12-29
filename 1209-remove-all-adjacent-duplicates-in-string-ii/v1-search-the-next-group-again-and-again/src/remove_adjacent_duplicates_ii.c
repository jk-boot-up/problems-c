#include "remove_adjacent_duplicates_ii.h"

#include <string.h>

#include "util.h"

/* Returns the start of the first k equal letters, or -1. */
static int find_group(const char *text, int k) {
    int run = 0;
    for (int i = 0; text[i]; i++) {
        run = i > 0 && text[i] == text[i - 1] ? run + 1 : 1;
        if (run == k) return i - k + 1;
    }
    return -1;
}

char *remove_duplicates(const char *s, int k) {
    char *text = copy_str(s);
    int start;
    while ((start = find_group(text, k)) >= 0) {
        char *rest = text + start + k;
        memmove(text + start, rest, strlen(rest) + 1);
    }
    return text;
}
