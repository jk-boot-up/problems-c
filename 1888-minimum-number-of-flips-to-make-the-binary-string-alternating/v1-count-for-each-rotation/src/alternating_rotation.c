#include "alternating_rotation.h"

#include <string.h>

#include "util.h"

int min_flips(const char *s) {
    int n = (int)strlen(s), best = n;
    for (int r = 0; r < n; r++) {
        int wrong = 0;
        for (int i = 0; i < n; i++) wrong += s[(r + i) % n] - '0' != i % 2;
        best = imin(best, imin(wrong, n - wrong));
    }
    return best;
}
