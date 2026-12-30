#include "reveal_cards_increasing.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void deck_revealed_increasing(const int *deck, int n, int *out) {
    int *sorted = copy_ints(deck, n), *queue = xmalloc((size_t)(2 * n) * sizeof *queue), head = 0, tail = 0;
    sort_ints(sorted, n);
    for (int i = 0; i < n; i++) queue[tail++] = i;
    for (int i = 0; i < n; i++) {
        out[queue[head++]] = sorted[i];
        if (head < tail) {
            queue[tail++] = queue[head];
            head++;
        }
    }
    free(sorted);
    free(queue);
}
