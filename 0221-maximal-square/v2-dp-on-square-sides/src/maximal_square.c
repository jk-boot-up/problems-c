#include "maximal_square.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int maximal_square(int m, int n, char matrix[m][n + 1]) {
    int best = 0;
    int (*side)[n + 1] = xcalloc((size_t)m + 1, sizeof *side); /* largest square whose last cell is this one */
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (matrix[i - 1][j - 1] == '1') {
                side[i][j] = 1 + imin(side[i - 1][j - 1], imin(side[i - 1][j], side[i][j - 1]));
                best = imax(best, side[i][j]);
            }
        }
    }
    free(side);
    return best * best;
}
