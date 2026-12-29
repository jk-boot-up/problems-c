#include "max_product_word_lengths.h"

#include <string.h>

int max_product(char *const *words, int n) {
    int best = 0;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            int product = (int)(strlen(words[i]) * strlen(words[j]));
            if (product > best && !strpbrk(words[i], words[j])) best = product; /* strpbrk finds a common letter */
        }
    }
    return best;
}
