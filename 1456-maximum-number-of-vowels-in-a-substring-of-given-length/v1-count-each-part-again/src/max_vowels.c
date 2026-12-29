#include "max_vowels.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

int max_vowels(const char *s, int k) {
    int n = (int)strlen(s), best = 0;
    for (int start = 0; start + k <= n; start++) {
        int count = 0;
        for (int i = start; i < start + k; i++) count += strchr("aeiou", s[i]) != NULL;
        best = imax(best, count);
    }
    return best;
}
