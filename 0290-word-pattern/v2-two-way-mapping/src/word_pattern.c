#include "word_pattern.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "hash_map.h"
#include "util.h"

bool word_pattern(const char *pattern, const char *s) {
    char *copy = copy_str(s); /* strtok writes into its input */
    const char *letter_to_word[26] = {NULL};
    StrMap word_to_letter = {0};
    bool ok = true;
    for (char *w = strtok(copy, " "); ok && (w || *pattern); w = strtok(NULL, " "), pattern++) {
        if (!w || !*pattern) { /* one of them is longer */
            ok = false;
            break;
        }
        const char **word = &letter_to_word[*pattern - 'a'];
        if (!*word) *word = w;
        long long *letter = smap_at(&word_to_letter, w);
        if (!*letter) *letter = *pattern;
        ok = strcmp(*word, w) == 0 && *letter == *pattern;
    }
    smap_free(&word_to_letter);
    free(copy);
    return ok;
}
