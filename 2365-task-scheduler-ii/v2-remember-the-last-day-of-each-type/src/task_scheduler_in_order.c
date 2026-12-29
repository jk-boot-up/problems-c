#include "task_scheduler_in_order.h"

#include "hash_map.h"
#include "util.h"

long long task_scheduler_ii(const int *tasks, int n, int space) {
    HashMap last = {0}; /* type -> last day */
    long long day = 0;
    for (int i = 0; i < n; i++) {
        long long *before = map_at(&last, tasks[i]); /* 0 if there was none */
        day++;
        if (*before > 0) day = lmax(day, *before + space + 1);
        *before = day;
    }
    map_free(&last);
    return day;
}
