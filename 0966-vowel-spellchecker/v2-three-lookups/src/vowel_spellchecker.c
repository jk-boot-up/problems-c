#include "vowel_spellchecker.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"

/* Returns the word in small letters, with '*' for every vowel if mask is true. The caller frees it. */
static char *normal_form(const char *word, bool mask) {
    char *out = copy_str(word);
    for (char *c = out; *c; c++) {
        *c = (char)tolower((unsigned char)*c);
        if (mask && strchr("aeiou", *c)) *c = '*';
    }
    return out;
}

void spellchecker(char *const *wordlist, int n, char *const *queries, int count, const char **out) {
    StrMap exact = {0}, lower = {0}, masked = {0}; /* word or normal form -> index of the first word with it */
    for (int w = n - 1; w >= 0; w--) {
        char *small = normal_form(wordlist[w], false), *mask = normal_form(wordlist[w], true);
        smap_put(&exact, wordlist[w], w);
        smap_put(&lower, small, w);
        smap_put(&masked, mask, w);
        free(small);
        free(mask);
    }
    for (int i = 0; i < count; i++) {
        char *small = normal_form(queries[i], false), *mask = normal_form(queries[i], true);
        long long w = smap_get(&exact, queries[i], smap_get(&lower, small, smap_get(&masked, mask, -1)));
        out[i] = w < 0 ? "" : wordlist[w];
        free(small);
        free(mask);
    }
    smap_free(&exact);
    smap_free(&lower);
    smap_free(&masked);
}
