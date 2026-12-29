#include "max_vowels.h"

#include <stdlib.h>
#include <string.h>

#include "util.h"

static int vowel(char c) {
    return strchr("aeiou", c) != NULL;
}

int max_vowels(const char *s, int k) {
    int count = 0, best = 0;
    for (int i = 0; s[i]; i++) {
        count += vowel(s[i]);
        if (i >= k) count -= vowel(s[i - k]);
        best = imax(best, count);
    }
    return best;
}
