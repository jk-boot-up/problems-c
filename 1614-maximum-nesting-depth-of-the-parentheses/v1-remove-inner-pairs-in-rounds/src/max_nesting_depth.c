#include "max_nesting_depth.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

int max_depth(const char *s) {
    char *text = xmalloc(strlen(s) + 1);
    int size = 0, rounds = 0;
    for (; *s; s++) {
        if (*s == '(' || *s == ')') text[size++] = *s;
    }
    for (; size > 0; rounds++) {
        int kept = 0;
        for (int i = 0; i < size; i++) {
            if (i + 1 < size && text[i] == '(' && text[i + 1] == ')') i++;
            else text[kept++] = text[i];
        }
        size = kept;
    }
    free(text);
    return rounds;
}
