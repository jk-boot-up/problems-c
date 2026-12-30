#include "russian_doll_envelopes.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Orders by rising width, then by falling height. */
static int cmp_envelope(const void *a, const void *b) {
    int width = cmp_int(a, b);
    return width != 0 ? width : cmp_int((const int *)b + 1, (const int *)a + 1);
}

int max_envelopes(int (*envelopes)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), *tails = xmalloc((size_t)n * sizeof *tails), size = 0;
    memcpy(e, envelopes, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_envelope);
    for (int i = 0; i < n; i++) {
        int lo = 0, hi = size;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (tails[mid] >= e[i][1]) hi = mid; else lo = mid + 1;
        }
        tails[lo] = e[i][1];
        if (lo == size) size++;
    }
    free(e);
    free(tails);
    return size;
}
