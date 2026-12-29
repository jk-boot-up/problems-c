#include "isomorphic_strings.h"

#include <stdbool.h>
#include <string.h>

bool is_isomorphic(const char *s, const char *t) {
    for (int i = 0; s[i]; i++) {
        if (strchr(s, s[i]) - s != strchr(t, t[i]) - t) return false;
    }
    return true;
}
