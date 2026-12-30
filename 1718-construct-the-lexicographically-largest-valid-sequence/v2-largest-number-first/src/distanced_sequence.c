#include "distanced_sequence.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

static bool fill(int *sequence, bool *used, int n, int place) {
    int size = 2 * n - 1;
    while (place < size && sequence[place] != 0) place++;
    if (place == size) return true;
    for (int x = n; x > 0; x--) {
        int partner = x == 1 ? place : place + x;
        if (used[x] || partner >= size || sequence[partner] != 0) continue;
        used[x] = true;
        sequence[place] = sequence[partner] = x;
        if (fill(sequence, used, n, place + 1)) return true;
        sequence[place] = sequence[partner] = 0;
        used[x] = false;
    }
    return false;
}

void construct_distanced_sequence(int n, int *out) {
    bool *used = xcalloc((size_t)n + 1, sizeof *used);
    memset(out, 0, (size_t)(2 * n - 1) * sizeof *out);
    fill(out, used, n, 0);
    free(used);
}
