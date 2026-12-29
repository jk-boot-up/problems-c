#include "smallest_distinct_subsequence.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

/* taken holds the size letters chosen so far; best the smallest complete choice. */
static void choose(const char *s, char *taken, int size, int need, char *best) {
    if (size == need) {
        taken[size] = '\0';
        if (strcmp(taken, best) < 0) strcpy(best, taken);
        return;
    }
    if (!*s) return;
    if (!memchr(taken, *s, (size_t)size)) {
        taken[size] = *s;
        choose(s + 1, taken, size + 1, need, best);
    }
    choose(s + 1, taken, size, need, best);
}

char *smallest_subsequence(const char *s) {
    char taken[27] = "", best[27] = "~"; /* '~' is larger than all letters */
    int need = 0;
    for (char c = 'a'; c <= 'z'; c++) need += strchr(s, c) != NULL;
    choose(s, taken, 0, need, best);
    return copy_str(best);
}
