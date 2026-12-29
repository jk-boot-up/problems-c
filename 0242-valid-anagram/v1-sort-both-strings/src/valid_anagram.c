#include "valid_anagram.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "util.h"

static char *sorted(const char *s) {
    char *a = copy_str(s);
    qsort(a, strlen(a), 1, cmp_char);
    return a;
}

bool is_anagram(const char *s, const char *t) {
    char *a = sorted(s), *b = sorted(t);
    bool same = strcmp(a, b) == 0;
    free(a);
    free(b);
    return same;
}
