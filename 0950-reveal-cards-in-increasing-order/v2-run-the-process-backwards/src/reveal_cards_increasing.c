#include "reveal_cards_increasing.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

void deck_revealed_increasing(const int *deck, int n, int *out) {
    int *sorted = copy_ints(deck, n), *cards = xmalloc((size_t)(2 * n) * sizeof *cards);
    int head = 2 * n, tail = 2 * n; /* the cards lie from head to tail and grow to the front */
    sort_ints(sorted, n);
    for (int i = n - 1; i >= 0; i--) {
        if (head < tail) {
            int bottom = cards[--tail];
            cards[--head] = bottom;
        }
        cards[--head] = sorted[i];
    }
    memcpy(out, cards + head, (size_t)n * sizeof *out);
    free(sorted);
    free(cards);
}
