#include "power_of_string.h"

#include "util.h"

int max_power(const char *s) {
    int best = 1, run = 1;
    for (int i = 1; s[i]; i++) {
        run = s[i] == s[i - 1] ? run + 1 : 1;
        best = imax(best, run);
    }
    return best;
}
