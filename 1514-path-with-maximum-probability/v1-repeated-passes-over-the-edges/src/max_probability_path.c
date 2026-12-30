#include "max_probability_path.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

double max_probability(int n, int (*edges)[2], int count, const double *prob, int start, int end) {
    double *best = xcalloc((size_t)n, sizeof *best);
    best[start] = 1;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < count; i++) {
            double *a = &best[edges[i][0]], *b = &best[edges[i][1]];
            if (*a * prob[i] > *b) {
                *b = *a * prob[i];
                changed = true;
            }
            if (*b * prob[i] > *a) {
                *a = *b * prob[i];
                changed = true;
            }
        }
    }
    double result = best[end];
    free(best);
    return result;
}
