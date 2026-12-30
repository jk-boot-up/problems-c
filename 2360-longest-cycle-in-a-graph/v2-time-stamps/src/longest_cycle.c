#include "longest_cycle.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_cycle(const int *edges, int n) {
    int *time = xcalloc((size_t)n, sizeof *time), clock = 1, best = -1; /* time of the visit; 0 = not visited */
    for (int i = 0; i < n; i++) {
        int start = clock, at = i;
        while (at != -1 && time[at] == 0) {
            time[at] = clock++;
            at = edges[at];
        }
        if (at != -1 && time[at] >= start) best = imax(best, clock - time[at]); /* met this walk again */
    }
    free(time);
    return best;
}
