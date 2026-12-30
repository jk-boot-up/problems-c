#include "reverse_vowels.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static bool is_vowel(char c) {
    return strchr("aeiouAEIOU", c) != NULL;
}

char *reverse_vowels(const char *s) {
    char *out = copy_str(s), *vowels = xmalloc(strlen(s)); /* a stack */
    int size = 0;
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) vowels[size++] = s[i];
    }
    for (int i = 0; s[i]; i++) {
        if (is_vowel(s[i])) out[i] = vowels[--size];
    }
    free(vowels);
    return out;
}
