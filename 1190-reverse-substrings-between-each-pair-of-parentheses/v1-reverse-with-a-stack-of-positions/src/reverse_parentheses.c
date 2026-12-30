#include "reverse_parentheses.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

char *reverse_parentheses(const char *s) {
    size_t n = strlen(s);
    char *out = xmalloc(n + 1);
    int *starts = xmalloc((n + 1) * sizeof *starts), open = 0, size = 0; /* size of out at each open '(' */
    for (; *s; s++) {
        if (*s == '(') {
            starts[open++] = size;
        } else if (*s == ')') {
            for (int i = starts[--open], j = size - 1; i < j; i++, j--) {
                char t = out[i];
                out[i] = out[j];
                out[j] = t;
            }
        } else {
            out[size++] = *s;
        }
    }
    out[size] = '\0';
    free(starts);
    return out;
}
