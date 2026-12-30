#include "sort_vowels.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static bool is_vowel(char c) { return strchr("aeiouAEIOU", c); }

char *sort_vowels(const char *s) {
    char *out = copy_str(s), *vowels = xmalloc(strlen(s) + 1);
    size_t size = 0, next = 0;
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) vowels[size++] = s[i];
    }
    qsort(vowels, size, 1, cmp_char);
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) out[i] = vowels[next++];
    }
    free(vowels);
    return out;
}
