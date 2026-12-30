#include "vowel_strings_in_ranges.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

static bool is_vowel(char c) { return strchr("aeiou", c) != NULL; }

void vowel_strings(char *const *words, int n, int (*queries)[2], int count, int *answer) {
    int *good = xcalloc((size_t)n + 1, sizeof *good); /* good[i]: matching words among the first i */
    for (int i = 0; i < n; i++) {
        good[i + 1] = good[i] + (is_vowel(words[i][0]) && is_vowel(words[i][strlen(words[i]) - 1]));
    }
    for (int q = 0; q < count; q++) answer[q] = good[queries[q][1] + 1] - good[queries[q][0]];
    free(good);
}
