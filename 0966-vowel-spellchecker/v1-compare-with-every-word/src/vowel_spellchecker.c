#include "vowel_spellchecker.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static bool is_vowel(int c) { return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u'; }

/* Returns whether both words are equal without regard to the case, and if any_vowel is true, up to exchanged vowels. */
static bool similar(const char *a, const char *b, bool any_vowel) {
    for (; *a && *b; a++, b++) {
        int x = tolower((unsigned char)*a), y = tolower((unsigned char)*b);
        if (x != y && !(any_vowel && is_vowel(x) && is_vowel(y))) return false;
    }
    return !*a && !*b;
}

void spellchecker(char *const *wordlist, int n, char *const *queries, int count, const char **out) {
    for (int i = 0; i < count; i++) {
        const char *q = queries[i], *exact = NULL, *lower = NULL, *masked = NULL;
        for (int w = 0; w < n && !exact; w++) {
            const char *word = wordlist[w];
            if (strcmp(word, q) == 0) exact = word;
            if (!lower && similar(word, q, false)) lower = word;
            if (!masked && similar(word, q, true)) masked = word;
        }
        out[i] = exact ? exact : lower ? lower : masked ? masked : "";
    }
}
