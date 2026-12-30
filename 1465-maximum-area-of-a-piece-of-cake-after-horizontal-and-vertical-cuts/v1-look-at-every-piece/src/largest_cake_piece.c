#include "largest_cake_piece.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Returns the n cuts and both edges, sorted. The caller frees them. */
static int *edges(int size, const int *cuts, int n) {
    int *all = xmalloc(((size_t)n + 2) * sizeof *all);
    memcpy(all, cuts, (size_t)n * sizeof *all);
    all[n] = 0;
    all[n + 1] = size;
    sort_ints(all, n + 2);
    return all;
}

int max_area(int h, int w, const int *horizontal_cuts, int m, const int *vertical_cuts, int n) {
    int *rows = edges(h, horizontal_cuts, m), *cols = edges(w, vertical_cuts, n);
    long long best = 0;
    for (int r = 1; r < m + 2; r++) {
        for (int c = 1; c < n + 2; c++) best = lmax(best, (long long)(rows[r] - rows[r - 1]) * (cols[c] - cols[c - 1]));
    }
    free(rows);
    free(cols);
    return (int)(best % 1000000007);
}
