#include "alternating_rotation.h"

#include <string.h>

#include "util.h"

int min_flips(const char *s) {
    int n = (int)strlen(s), wrong = 0; /* characters that do not fit 0101... */
    for (int i = 0; i < n; i++) wrong += s[i] - '0' != i % 2;
    int best = imin(wrong, n - wrong);
    for (int i = 0; i < n; i++) {
        int bit = s[i] - '0';
        wrong -= bit != i % 2;
        wrong += bit != (i + n) % 2;
        best = imin(best, imin(wrong, n - wrong));
    }
    return best;
}
