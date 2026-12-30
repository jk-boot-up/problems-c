#include "min_cost_to_hire_workers.h"

#include <float.h>
#include <math.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

double mincost_to_hire_workers(const int *quality, const int *wage, int n, int k) {
    int *available = xmalloc((size_t)n * sizeof *available);
    double best = DBL_MAX;
    for (int i = 0; i < n; i++) { /* worker i gets exactly the own wage */
        int size = 0, sum = 0;
        for (int j = 0; j < n; j++) {
            if ((long long)wage[j] * quality[i] <= (long long)wage[i] * quality[j]) available[size++] = quality[j];
        }
        if (size < k) continue;
        sort_ints(available, size);
        for (int j = 0; j < k; j++) sum += available[j];
        best = fmin(best, (double)sum * wage[i] / quality[i]);
    }
    free(available);
    return best;
}
