#include "max_product_word_lengths.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_product(char *const *words, int n) {
    int *mask = xcalloc((size_t)n, sizeof *mask), best = 0; /* one bit per letter of a word */
    for (int i = 0; i < n; i++) {
        for (const char *c = words[i]; *c; c++) mask[i] |= 1 << (*c - 'a');
    }
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if ((mask[i] & mask[j]) == 0) best = imax(best, (int)(strlen(words[i]) * strlen(words[j])));
        }
    }
    free(mask);
    return best;
}
