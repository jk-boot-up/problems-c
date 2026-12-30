#include "champagne_tower.h"

#include <math.h>
#include <stdlib.h>

#include "alloc.h"

double champagne_tower(int poured, int query_row, int query_glass) {
    double *row = xcalloc((size_t)query_row + 2, sizeof *row);
    row[0] = poured;
    for (int r = 0; r < query_row; r++) {
        for (int g = r; g >= 0; g--) {
            double half = fmax(0, (row[g] - 1) / 2);
            row[g + 1] += half;
            row[g] = half;
        }
    }
    double result = fmin(1, row[query_glass]);
    free(row);
    return result;
}
