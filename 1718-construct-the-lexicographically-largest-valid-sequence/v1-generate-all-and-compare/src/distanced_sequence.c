#include "distanced_sequence.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

/* Places the numbers from x down to 1 and keeps the largest complete sequence in best. */
static void place(int *sequence, int *best, int size, int x) {
    if (x == 0) {
        int i = 0;
        while (i < size && sequence[i] == best[i]) i++;
        if (i < size && sequence[i] > best[i]) memcpy(best, sequence, (size_t)size * sizeof *best);
        return;
    }
    int distance = x == 1 ? 0 : x;
    for (int i = 0; i + distance < size; i++) {
        if (sequence[i] != 0 || sequence[i + distance] != 0) continue;
        sequence[i] = sequence[i + distance] = x;
        place(sequence, best, size, x - 1);
        sequence[i] = sequence[i + distance] = 0;
    }
}

void construct_distanced_sequence(int n, int *out) {
    int size = 2 * n - 1, *sequence = xcalloc((size_t)size, sizeof *sequence);
    memset(out, 0, (size_t)size * sizeof *out);
    place(sequence, out, size, n);
    free(sequence);
}
