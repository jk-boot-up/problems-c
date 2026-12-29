#include "job_schedule_difficulty.h"

#include <limits.h>

#include "util.h"

static int best(const int *jobs, int n, int d) {
    int hardest = 0, result = INT_MAX;
    for (int j = 0; j <= n - d; j++) { /* the last job of the first day */
        hardest = imax(hardest, jobs[j]);
        if (d > 1) result = imin(result, hardest + best(jobs + j + 1, n - j - 1, d - 1));
    }
    return d == 1 ? hardest : result;
}

int min_difficulty(const int *jobs, int n, int d) {
    return n < d ? -1 : best(jobs, n, d);
}
