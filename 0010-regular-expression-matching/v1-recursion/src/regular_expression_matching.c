#include "regular_expression_matching.h"

#include <stdbool.h>

bool is_match(const char *s, const char *p) {
    if (*p == '\0') return *s == '\0';
    bool first = *s && (*p == '.' || *p == *s);
    if (p[1] == '*') return is_match(s, p + 2) || (first && is_match(s + 1, p));
    return first && is_match(s + 1, p + 1);
}
