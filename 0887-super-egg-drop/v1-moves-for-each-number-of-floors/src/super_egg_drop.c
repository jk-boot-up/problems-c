#include "super_egg_drop.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int super_egg_drop(int k, int n) {
    int *moves = xmalloc(((size_t)n + 1) * sizeof *moves), *fewer = xmalloc(((size_t)n + 1) * sizeof *fewer);
    for (int f = 0; f <= n; f++) moves[f] = f; /* one egg: floor by floor */
    for (int e = 2; e <= k; e++) {
        int *old = fewer; /* fewer: the moves with one egg less */
        fewer = moves;
        moves = old;
        moves[0] = 0;
        for (int f = 1; f <= n; f++) {
            int lo = 1, hi = f; /* first floor at which breaking is at least as bad */
            while (lo < hi) {
                int x = lo + (hi - lo) / 2;
                if (fewer[x - 1] >= moves[f - x]) hi = x; else lo = x + 1;
            }
            int best = imax(fewer[lo - 1], moves[f - lo]);
            if (lo > 1) best = imin(best, imax(fewer[lo - 2], moves[f - lo + 1]));
            moves[f] = 1 + best;
        }
    }
    int result = moves[n];
    free(moves);
    free(fewer);
    return result;
}
