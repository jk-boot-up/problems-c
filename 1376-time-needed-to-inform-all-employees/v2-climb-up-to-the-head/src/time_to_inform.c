#include "time_to_inform.h"

#include <stdlib.h>

#include "util.h"

int num_of_minutes(int n, int head_id, const int *manager, const int *inform_time) {
    int *boss = copy_ints(manager, n), *total = copy_ints(inform_time, n), latest = 0;
    boss[head_id] = -1;
    for (int i = 0; i < n; i++) {
        int time = 0;
        for (int p = i; boss[p] >= 0; p = boss[p]) time += total[boss[p]];
        latest = imax(latest, time);
        for (int p = i; boss[p] >= 0;) { /* later ways can end at these employees */
            int above = boss[p], time_above = time - total[above];
            total[p] += time;
            boss[p] = -1;
            time = time_above;
            p = above;
        }
    }
    free(boss);
    free(total);
    return latest;
}
