#include "is_subsequence.h"

#include <stdbool.h>

bool is_subsequence(const char *s, const char *t) {
    if (*s == '\0') return true;
    if (*t == '\0') return false;
    return is_subsequence(*s == *t ? s + 1 : s, t + 1);
}
