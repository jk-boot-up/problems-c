#include "find_the_difference.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

char find_the_difference(const char *s, const char *t) {
    size_t n = strlen(s), i = 0;
    char *a = copy_str(s), *b = copy_str(t);
    qsort(a, n, 1, cmp_char);
    qsort(b, n + 1, 1, cmp_char);
    while (i < n && a[i] == b[i]) i++;
    char added = b[i];
    free(a);
    free(b);
    return added;
}
