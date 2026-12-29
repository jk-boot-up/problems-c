#include "strange_printer.h"

#include <string.h>

#include "util.h"

/* Turns for the letters in front of end. */
static int turns(const char *s, const char *end) {
    if (s == end) return 0;
    int best = 1 + turns(s + 1, end);
    for (const char *k = s + 1; k < end; k++) {
        if (*k == *s) best = imin(best, turns(s, k) + turns(k + 1, end)); /* k is printed together with s */
    }
    return best;
}

int strange_printer(const char *s) {
    return turns(s, s + strlen(s));
}
