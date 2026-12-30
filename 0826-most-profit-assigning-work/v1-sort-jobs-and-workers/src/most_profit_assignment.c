#include "most_profit_assignment.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_profit_assignment(const int *difficulty, const int *profit, int n, const int *worker, int m) {
    int (*jobs)[2] = xmalloc((size_t)n * sizeof *jobs), *abilities = copy_ints(worker, m); /* {difficulty, profit} */
    for (int i = 0; i < n; i++) {
        jobs[i][0] = difficulty[i];
        jobs[i][1] = profit[i];
    }
    qsort(jobs, (size_t)n, sizeof *jobs, cmp_first);
    sort_ints(abilities, m);
    int total = 0, best = 0, next = 0;
    for (int i = 0; i < m; i++) {
        while (next < n && jobs[next][0] <= abilities[i]) best = imax(best, jobs[next++][1]);
        total += best;
    }
    free(jobs);
    free(abilities);
    return total;
}
