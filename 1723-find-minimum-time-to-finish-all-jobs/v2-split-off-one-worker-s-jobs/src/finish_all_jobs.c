#include "finish_all_jobs.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int minimum_time_required(const int *jobs, int n, int k) {
    int all = 1 << n, *sum = xcalloc((size_t)all, sizeof *sum); /* total time of each set of jobs */
    for (int mask = 1; mask < all; mask++) sum[mask] = sum[mask & (mask - 1)] + jobs[__builtin_ctz((unsigned)mask)];
    int *time = copy_ints(sum, all); /* one worker does everything */
    for (int worker = 2; worker <= k; worker++) {
        for (int mask = all - 1; mask > 0; mask--) {
            for (int mine = mask; mine > 0; mine = (mine - 1) & mask) {
                time[mask] = imin(time[mask], imax(sum[mine], time[mask ^ mine]));
            }
        }
    }
    int result = time[all - 1];
    free(sum);
    free(time);
    return result;
}
