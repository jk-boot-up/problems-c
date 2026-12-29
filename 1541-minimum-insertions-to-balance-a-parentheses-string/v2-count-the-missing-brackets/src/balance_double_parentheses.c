#include "balance_double_parentheses.h"

int min_insertions(const char *s) {
    int inserted = 0, needed = 0; /* needed: closing brackets */
    for (; *s; s++) {
        if (*s == '(') {
            if (needed % 2 == 1) {
                inserted++;
                needed--;
            }
            needed += 2;
        } else if (--needed < 0) {
            inserted++;
            needed = 1;
        }
    }
    return inserted + needed;
}
