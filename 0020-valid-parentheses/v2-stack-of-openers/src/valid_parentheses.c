#include "valid_parentheses.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

bool is_valid(const char *s) {
    char *stack = xmalloc(strlen(s) + 1); /* the closers we still expect */
    int top = 0;
    bool ok = true;
    for (; *s && ok; s++) {
        switch (*s) {
            case '(': stack[top++] = ')'; break;
            case '[': stack[top++] = ']'; break;
            case '{': stack[top++] = '}'; break;
            default: ok = top > 0 && stack[--top] == *s;
        }
    }
    free(stack);
    return ok && top == 0;
}
