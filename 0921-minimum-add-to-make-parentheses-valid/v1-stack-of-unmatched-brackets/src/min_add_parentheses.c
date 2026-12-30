#include "min_add_parentheses.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int min_add_to_make_valid(const char *s) {
    char *stack = xmalloc(strlen(s) + 1); /* the brackets without a partner so far */
    int size = 0;
    for (; *s; s++) {
        if (*s == ')' && size > 0 && stack[size - 1] == '(') size--;
        else stack[size++] = *s;
    }
    free(stack);
    return size;
}
