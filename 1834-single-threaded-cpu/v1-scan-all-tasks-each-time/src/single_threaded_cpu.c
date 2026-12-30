#include "single_threaded_cpu.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void get_order(int (*tasks)[2], int n, int *order) {
    bool *done = xcalloc((size_t)n, sizeof *done);
    long long time = 0;
    for (int k = 0; k < n;) {
        int best = -1, earliest = INT_MAX;
        for (int i = 0; i < n; i++) {
            if (done[i]) continue;
            earliest = imin(earliest, tasks[i][0]);
            if (tasks[i][0] <= time && (best < 0 || tasks[i][1] < tasks[best][1])) best = i;
        }
        if (best < 0) { /* nothing to do yet */
            time = earliest;
            continue;
        }
        done[best] = true;
        order[k++] = best;
        time += tasks[best][1];
    }
    free(done);
}
