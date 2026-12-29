#include "successful_pairs.h"

#include <stdlib.h>

#include "util.h"

void successful_pairs(const int *spells, int n, const int *potions, int m, long long success, int *out) {
    int *p = copy_ints(potions, m);
    sort_ints(p, m);
    for (int i = 0; i < n; i++) {
        long long need = (success + spells[i] - 1) / spells[i]; /* rounded up */
        int lo = 0, hi = m;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (p[mid] < need) lo = mid + 1; else hi = mid;
        }
        out[i] = m - lo;
    }
    free(p);
}
