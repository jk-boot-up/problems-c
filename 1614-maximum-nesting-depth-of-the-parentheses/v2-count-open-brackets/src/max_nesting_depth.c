#include "max_nesting_depth.h"

#include "util.h"

int max_depth(const char *s) {
    int depth = 0, best = 0;
    for (; *s; s++) {
        if (*s == '(') best = imax(best, ++depth);
        else if (*s == ')') depth--;
    }
    return best;
}
