#include "vowel_strings_in_ranges.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static bool is_vowel(char c) { return strchr("aeiou", c) != NULL; }

void vowel_strings(char *const *words, int n, int (*queries)[2], int count, int *answer) {
    (void)n;
    for (int q = 0; q < count; q++) {
        answer[q] = 0;
        for (int i = queries[q][0]; i <= queries[q][1]; i++) {
            answer[q] += is_vowel(words[i][0]) && is_vowel(words[i][strlen(words[i]) - 1]);
        }
    }
}
