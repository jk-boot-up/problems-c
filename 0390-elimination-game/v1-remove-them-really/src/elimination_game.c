#include "elimination_game.h"

#include <stdlib.h>

#include "alloc.h"

int last_remaining(int n) {
    int *list = xmalloc((size_t)n * sizeof *list), *next = xmalloc((size_t)n * sizeof *next);
    for (int i = 0; i < n; i++) list[i] = i + 1;
    for (int count = n; count > 1;) {
        count /= 2;
        /* written in reverse, so the next round starts on the left again */
        for (int i = 0; i < count; i++) next[count - 1 - i] = list[2 * i + 1];
        int *old = list;
        list = next;
        next = old;
    }
    int last = list[0];
    free(list);
    free(next);
    return last;
}
