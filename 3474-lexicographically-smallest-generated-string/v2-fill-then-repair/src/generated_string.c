#include "generated_string.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

/* Writes the word and returns whether it is possible; all places are 0 at the beginning. */
static bool generate(char *word, bool *is_free, const char *str1, int n, const char *str2, int m) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m && str1[i] == 'T'; j++) {
            if (word[i + j] && word[i + j] != str2[j]) return false;
            word[i + j] = str2[j];
        }
    }
    for (int i = 0; i < n + m - 1; i++) {
        is_free[i] = !word[i];
        if (is_free[i]) word[i] = 'a';
    }
    for (int i = 0; i < n; i++) {
        if (str1[i] == 'T' || memcmp(word + i, str2, (size_t)m) != 0) continue;
        int j = i + m - 1;
        while (j >= i && !is_free[j]) j--;
        if (j < i) return false;
        word[j] = 'b';
        is_free[j] = false;
    }
    return true;
}

char *generate_string(const char *str1, const char *str2) {
    int n = (int)strlen(str1), m = (int)strlen(str2);
    char *word = xcalloc((size_t)(n + m), 1);
    bool *is_free = xcalloc((size_t)(n + m), sizeof *is_free);
    if (!generate(word, is_free, str1, n, str2, m)) word[0] = '\0';
    free(is_free);
    return word;
}
