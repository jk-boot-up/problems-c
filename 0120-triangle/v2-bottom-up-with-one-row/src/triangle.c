#include "triangle.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int minimum_total(int *const *triangle, int n) {
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int i = n - 1; i >= 0; i--) {
        for (int j = 0; j <= i; j++) {
            best[j] = triangle[i][j] + imin(best[j], best[j + 1]);
        }
    }
    int total = best[0];
    free(best);
    return total;
}
