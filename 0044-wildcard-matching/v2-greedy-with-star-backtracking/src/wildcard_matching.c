#include "wildcard_matching.h"

#include <stdbool.h>
#include <stdlib.h>

bool is_match(const char *s, const char *p) {
    const char *star = NULL, *mark = s; /* the last star, and where the text after its match begins */
    while (*s) {
        if (*p == '*') {
            star = p++;
            mark = s;
        } else if (*p == '?' || *p == *s) {
            s++;
            p++;
        } else if (star) { /* let the star take one character more */
            p = star + 1;
            s = ++mark;
        } else {
            return false;
        }
    }
    while (*p == '*') p++;
    return *p == '\0';
}
