#include "minimum_time_difference.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int find_min_difference(char *const *time_points, int n) {
    int *minutes = xmalloc((size_t)n * sizeof *minutes);
    for (int i = 0; i < n; i++) minutes[i] = 60 * atoi(time_points[i]) + atoi(time_points[i] + 3);
    sort_ints(minutes, n);
    int best = minutes[0] + 1440 - minutes[n - 1];
    for (int i = 1; i < n; i++) best = imin(best, minutes[i] - minutes[i - 1]);
    free(minutes);
    return best;
}
