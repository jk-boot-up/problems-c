#include "h_index.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int h_index(const int *citations, int n) {
    int *buckets = xcalloc((size_t)n + 1, sizeof *buckets);
    for (int i = 0; i < n; i++) {
        buckets[imin(citations[i], n)]++;
    }
    int h = n, papers = buckets[n];
    while (papers < h) {
        papers += buckets[--h];
    }
    free(buckets);
    return h;
}
