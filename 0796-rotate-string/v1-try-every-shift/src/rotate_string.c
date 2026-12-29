#include "rotate_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool rotate_string(const char *s, const char *goal) {
    size_t n = strlen(s);
    if (n != strlen(goal)) return false;
    for (size_t shift = 0; shift < n; shift++) {
        size_t i = 0;
        while (i < n && s[(shift + i) % n] == goal[i]) i++;
        if (i == n) return true;
    }
    return false;
}
