#include "process_tasks.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void assign_tasks(const int *servers, int n, const int *tasks, int m, int *out) {
    long long *free_at = xcalloc((size_t)n, sizeof *free_at), time = 0;
    for (int j = 0; j < m; j++) {
        long long earliest = LLONG_MAX;
        for (int i = 0; i < n; i++) earliest = lmin(earliest, free_at[i]);
        time = lmax(lmax(time, j), earliest);
        int best = -1;
        for (int i = 0; i < n; i++) {
            if (free_at[i] <= time && (best < 0 || servers[i] < servers[best])) best = i;
        }
        out[j] = best;
        free_at[best] = time + tasks[j];
    }
    free(free_at);
}
