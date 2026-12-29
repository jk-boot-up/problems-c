#include "minimum_length_after_removal.h"

#include <stdlib.h>
#include <string.h>

int min_length(const char *s) {
    char *stack = malloc(strlen(s) + 1);
    int size = 0;
    for (; *s; s++) {
        char top = size == 0 ? '\0' : stack[size - 1];
        if ((*s == 'B' && top == 'A') || (*s == 'D' && top == 'C')) size--;
        else stack[size++] = *s;
    }
    free(stack);
    return size;
}
