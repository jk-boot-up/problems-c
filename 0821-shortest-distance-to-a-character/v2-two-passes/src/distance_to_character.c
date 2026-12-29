#include "distance_to_character.h"

#include <string.h>

#include "util.h"

void shortest_to_char(const char *s, char c, int *out) {
    int n = (int)strlen(s), last = -n;
    for (int i = 0; i < n; i++) {
        if (s[i] == c) last = i;
        out[i] = i - last;
    }
    last = 2 * n;
    for (int i = n - 1; i >= 0; i--) {
        if (s[i] == c) last = i;
        out[i] = imin(out[i], last - i);
    }
}
