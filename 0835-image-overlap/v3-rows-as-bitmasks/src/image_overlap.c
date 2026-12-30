#include "image_overlap.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns each row as a number with one bit per cell. The caller frees them. */
static unsigned *rows(int n, int image[n][n]) {
    unsigned *rows = xcalloc((size_t)n, sizeof *rows);
    for (int i = 0; i < n * n; i++) rows[i / n] = rows[i / n] << 1 | (unsigned)image[i / n][i % n];
    return rows;
}

int largest_overlap(int n, int img1[n][n], int img2[n][n]) {
    unsigned *a = rows(n, img1), *b = rows(n, img2), mask = (1u << n) - 1;
    int best = 0;
    for (int dy = -n + 1; dy < n; dy++) {
        for (int dx = -n + 1; dx < n; dx++) {
            int overlap = 0;
            for (int r = imax(0, -dy); r < imin(n, n - dy); r++) {
                unsigned shifted = dx < 0 ? a[r] << -dx & mask : a[r] >> dx;
                overlap += __builtin_popcount(shifted & b[r + dy]);
            }
            best = imax(best, overlap);
        }
    }
    free(a);
    free(b);
    return best;
}
