#include "bulls_and_cows.h"

#include <stdio.h>

#include "util.h"

char *get_hint(const char *secret, const char *guess) {
    int bulls = 0, cows = 0, tally[10] = {0}; /* above 0: open digits of secret; below 0: open digits of guess */
    for (; *secret; secret++, guess++) {
        if (*secret == *guess) {
            bulls++;
            continue;
        }
        if (tally[*secret - '0']++ < 0) cows++;
        if (tally[*guess - '0']-- > 0) cows++;
    }
    char hint[32];
    snprintf(hint, sizeof hint, "%dA%dB", bulls, cows);
    return copy_str(hint);
}
