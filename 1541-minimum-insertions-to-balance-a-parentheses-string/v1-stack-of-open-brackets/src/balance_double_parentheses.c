#include "balance_double_parentheses.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int min_insertions(const char *s) {
    char *open = xmalloc(strlen(s) + 1); /* the stack */
    int size = 0, inserted = 0;
    for (int i = 0; s[i]; i++) {
        if (s[i] == '(') {
            open[size++] = '(';
            continue;
        }
        if (s[i + 1] == ')') i++; else inserted++;
        if (size == 0) inserted++; else size--;
    }
    free(open);
    return inserted + 2 * size;
}
