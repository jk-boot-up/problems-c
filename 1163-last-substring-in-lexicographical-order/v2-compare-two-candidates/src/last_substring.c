#include "last_substring.h"

#include <string.h>

#include "util.h"

const char *last_substring(const char *s) {
    int n = (int)strlen(s), best = 0, next = 1, same = 0;
    while (next + same < n) {
        char a = s[best + same], b = s[next + same];
        if (a == b) {
            same++;
            continue;
        }
        if (a > b) {
            next += same + 1;
        } else {
            best = imax(best + same + 1, next);
            next = best + 1;
        }
        same = 0;
    }
    return s + best;
}
