#include "min_steps_anagram.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int min_steps(const char *s, const char *t) {
    char *left = copy_str(t);
    for (; *s; s++) {
        char *at = strchr(left, *s);
        if (at) memmove(at, at + 1, strlen(at));
    }
    int steps = (int)strlen(left);
    free(left);
    return steps;
}
