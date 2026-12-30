#include "job_schedule_difficulty.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_difficulty(const int *jobs, int n, int d) {
    const int none = 1000000;
    if (n < d) return -1;
    int *best = xmalloc(((size_t)n + 1) * sizeof *best); /* best[j]: the first j jobs */
    for (int j = 0; j <= n; j++) best[j] = j == 0 ? 0 : none;
    for (int day = 1; day <= d; day++) {
        for (int j = n; j >= 0; j--) {
            int hardest = 0, smallest = none;
            for (int i = j; i >= day; i--) { /* jobs i to j on the last day */
                hardest = imax(hardest, jobs[i - 1]);
                smallest = imin(smallest, best[i - 1] + hardest);
            }
            best[j] = smallest;
        }
    }
    int result = best[n];
    free(best);
    return result;
}
