#include "last_substring.h"

#include <string.h>

const char *last_substring(const char *s) {
    const char *best = s;
    for (const char *start = s; *start; start++) {
        if (strcmp(start, best) > 0) best = start;
    }
    return best;
}
