#include "generated_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Completes the word, which has place letters; n and m are the lengths of both strings. */
static bool extend(char *word, int place, const char *str1, int n, const char *str2, int m) {
    if (place >= m && (memcmp(word + place - m, str2, (size_t)m) == 0) != (str1[place - m] == 'T')) return false;
    if (place == n + m - 1) return true;
    int letters = 3; /* one bit per letter: a, b and the forced ones */
    for (int i = imax(0, place - m + 1); i <= imin(place, n - 1); i++) {
        if (str1[i] == 'T') letters |= 1 << (str2[place - i] - 'a');
    }
    for (int c = 0; c < 26; c++) {
        if ((letters >> c & 1) == 0) continue;
        word[place] = (char)('a' + c);
        if (extend(word, place + 1, str1, n, str2, m)) return true;
    }
    return false;
}

char *generate_string(const char *str1, const char *str2) {
    int n = (int)strlen(str1), m = (int)strlen(str2);
    char *word = xcalloc((size_t)(n + m), 1);
    if (!extend(word, 0, str1, n, str2, m)) word[0] = '\0';
    return word;
}
