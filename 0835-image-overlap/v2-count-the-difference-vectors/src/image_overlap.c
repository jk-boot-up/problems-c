#include "image_overlap.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns the ones as row * n + column. */
static Vec ones(int n, int image[n][n]) {
    Vec cells = {0};
    for (int i = 0; i < n * n; i++) {
        if (image[i / n][i % n] == 1) vec_push(&cells, i);
    }
    return cells;
}

int largest_overlap(int n, int img1[n][n], int img2[n][n]) {
    Vec a = ones(n, img1), b = ones(n, img2);
    int (*count)[2 * n] = xcalloc(2 * (size_t)n, sizeof *count), best = 0; /* by the difference vector, plus n */
    for (int i = 0; i < a.len; i++) {
        for (int j = 0; j < b.len; j++) {
            int p = a.data[i], q = b.data[j];
            best = imax(best, ++count[q / n - p / n + n][q % n - p % n + n]);
        }
    }
    vec_free(&a);
    vec_free(&b);
    free(count);
    return best;
}
