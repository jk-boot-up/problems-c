#include "guess_the_word.h"

#include <stdlib.h>

#include "alloc.h"

static int matches(const char *a, const char *b) {
    int count = 0;
    for (int i = 0; i < 6; i++) count += a[i] == b[i];
    return count;
}

void find_secret_word(char *const *words, int n, Guess guess) {
    const char **left = xmalloc((size_t)n * sizeof *left); /* the words that fit all answers */
    for (int i = 0; i < n; i++) left[i] = words[i];
    while (n > 0) {
        const char *word = left[0];
        int answer = guess(word), kept = 0;
        if (answer == 6) break;
        for (int i = 0; i < n; i++) {
            if (matches(left[i], word) == answer) left[kept++] = left[i];
        }
        n = kept;
    }
    free(left);
}
