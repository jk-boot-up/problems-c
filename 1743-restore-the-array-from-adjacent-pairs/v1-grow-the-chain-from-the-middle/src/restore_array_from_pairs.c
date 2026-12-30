#include "restore_array_from_pairs.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void restore_array(int (*pairs)[2], int count, int *out) {
    int *chain = xmalloc((size_t)(2 * count + 2) * sizeof *chain), first = count, last = count + 1; /* grows from the middle */
    bool *used = xcalloc((size_t)count, sizeof *used);
    chain[first] = pairs[0][0];
    chain[last] = pairs[0][1];
    used[0] = true;
    while (last - first < count) {
        for (int i = 1; i < count; i++) {
            if (used[i]) continue;
            int a = pairs[i][0], b = pairs[i][1];
            used[i] = true;
            if (chain[first] == a) chain[--first] = b;
            else if (chain[first] == b) chain[--first] = a;
            else if (chain[last] == a) chain[++last] = b;
            else if (chain[last] == b) chain[++last] = a;
            else used[i] = false;
        }
    }
    memcpy(out, chain + first, (size_t)(count + 1) * sizeof *out);
    free(chain);
    free(used);
}
