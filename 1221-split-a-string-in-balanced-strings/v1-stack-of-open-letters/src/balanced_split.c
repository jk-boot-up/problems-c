#include "balanced_split.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int balanced_string_split(const char *s) {
    char *open = xmalloc(strlen(s) + 1); /* the stack */
    int size = 0, parts = 0;
    for (; *s; s++) {
        if (size == 0 || open[size - 1] == *s) open[size++] = *s;
        else size--;
        parts += size == 0;
    }
    free(open);
    return parts;
}
