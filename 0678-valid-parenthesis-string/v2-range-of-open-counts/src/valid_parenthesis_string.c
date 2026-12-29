#include "valid_parenthesis_string.h"

#include <stdbool.h>

#include "util.h"

bool check_valid_string(const char *s) {
    int lo = 0, hi = 0; /* fewest and most brackets that can be open */
    for (; *s; s++) {
        lo += *s == '(' ? 1 : -1;
        hi += *s == ')' ? -1 : 1;
        if (hi < 0) return false;
        lo = imax(lo, 0);
    }
    return lo == 0;
}
