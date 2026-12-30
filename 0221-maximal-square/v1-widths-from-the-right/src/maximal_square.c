#include "maximal_square.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximal_square(int m, int n, char matrix[m][n + 1]) {
    int best = 0;
    int (*width)[n] = xcalloc((size_t)m, sizeof *width); /* number of ones that end at a cell */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (matrix[r][c] == '0') continue;
            width[r][c] = c == 0 ? 1 : width[r][c - 1] + 1;
            int narrow = n;
            for (int h = 1; h <= r + 1; h++) {
                narrow = imin(narrow, width[r - h + 1][c]);
                if (narrow < h) break;
                best = imax(best, h);
            }
        }
    }
    free(width);
    return best * best;
}
