#include "distinct_subsequences.h"

#include <string.h>

int num_distinct(const char *s, const char *t) {
    if (*t == '\0') return 1;
    if (strlen(s) < strlen(t)) return 0;
    int ways = num_distinct(s + 1, t);
    if (*s == *t) ways += num_distinct(s + 1, t + 1);
    return ways;
}
