#include "most_profit_assignment.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_profit_assignment(const int *difficulty, const int *profit, int n, const int *worker, int m) {
    int max = 0, total = 0;
    for (int i = 0; i < m; i++) max = imax(max, worker[i]);
    int *best = xcalloc((size_t)max + 1, sizeof *best); /* best profit up to each difficulty */
    for (int i = 0; i < n; i++) {
        if (difficulty[i] <= max) best[difficulty[i]] = imax(best[difficulty[i]], profit[i]);
    }
    for (int d = 1; d <= max; d++) best[d] = imax(best[d], best[d - 1]);
    for (int i = 0; i < m; i++) total += best[worker[i]];
    free(best);
    return total;
}
