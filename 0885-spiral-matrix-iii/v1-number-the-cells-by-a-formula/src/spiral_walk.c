#include "spiral_walk.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns the place of a cell in the endless spiral from its offset to the start. */
static int number(int dr, int dc) {
    int k = imax(abs(dr), abs(dc));
    if (k == 0) return 0;
    int inner = (2 * k - 1) * (2 * k - 1);
    if (dc == k && dr > -k) return inner + dr + k - 1;
    if (dr == k) return inner + 2 * k - 1 + k - dc;
    if (dc == -k) return inner + 4 * k - 1 + k - dr;
    return inner + 6 * k - 1 + dc + k;
}

void spiral_matrix_iii(int rows, int cols, int r_start, int c_start, int (*out)[2]) {
    int n = rows * cols, (*cells)[2] = xmalloc((size_t)n * sizeof *cells); /* {place, r * cols + c} */
    for (int i = 0; i < n; i++) {
        cells[i][0] = number(i / cols - r_start, i % cols - c_start);
        cells[i][1] = i;
    }
    qsort(cells, (size_t)n, sizeof *cells, cmp_first);
    for (int i = 0; i < n; i++) {
        out[i][0] = cells[i][1] / cols;
        out[i][1] = cells[i][1] % cols;
    }
    free(cells);
}
