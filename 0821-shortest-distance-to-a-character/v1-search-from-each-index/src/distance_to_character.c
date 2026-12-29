#include "distance_to_character.h"

#include <string.h>

void shortest_to_char(const char *s, char c, int *out) {
    int n = (int)strlen(s);
    for (int i = 0; i < n; i++) {
        int d = 0;
        while (!(i - d >= 0 && s[i - d] == c) && !(i + d < n && s[i + d] == c)) d++;
        out[i] = d;
    }
}
