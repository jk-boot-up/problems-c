#include "palindromic_subsequences.h"

#include <string.h>

int count_palindromic_subsequence(const char *s) {
    int total = 0;
    for (char c = 'a'; c <= 'z'; c++) {
        const char *first = strchr(s, c), *last = strrchr(s, c);
        int middle = 0; /* the letters in between, one bit each */
        if (!first) continue;
        for (const char *p = first + 1; p < last; p++) middle |= 1 << (*p - 'a');
        total += __builtin_popcount(middle);
    }
    return total;
}
