#include "guess_the_word.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int matches(const char *a, const char *b) {
    int count = 0;
    for (int i = 0; i < 6; i++) count += a[i] == b[i];
    return count;
}

/* Returns the word after which the fewest words are left in the worst case. */
static const char *best_guess(const char **left, int n) {
    const char *best = NULL;
    int smallest = INT_MAX;
    for (int g = 0; g < n; g++) {
        int group[7] = {0}, worst = 0;
        for (int i = 0; i < n; i++) worst = imax(worst, ++group[matches(left[g], left[i])]);
        if (worst < smallest) {
            smallest = worst;
            best = left[g];
        }
    }
    return best;
}

void find_secret_word(char *const *words, int n, Guess guess) {
    const char **left = xmalloc((size_t)n * sizeof *left); /* the words that fit all answers */
    for (int i = 0; i < n; i++) left[i] = words[i];
    while (n > 0) {
        const char *word = best_guess(left, n);
        int answer = guess(word), kept = 0;
        if (answer == 6) break;
        for (int i = 0; i < n; i++) {
            if (matches(left[i], word) == answer) left[kept++] = left[i];
        }
        n = kept;
    }
    free(left);
}
