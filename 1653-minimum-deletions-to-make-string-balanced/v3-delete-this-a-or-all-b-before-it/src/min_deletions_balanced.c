#include "min_deletions_balanced.h"

#include "util.h"

int minimum_deletions(const char *s) {
    int deletions = 0, b = 0;
    for (; *s; s++) {
        if (*s == 'b') b++;
        else deletions = imin(deletions + 1, b);
    }
    return deletions;
}
