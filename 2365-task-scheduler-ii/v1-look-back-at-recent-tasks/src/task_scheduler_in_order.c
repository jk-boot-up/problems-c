#include "task_scheduler_in_order.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

long long task_scheduler_ii(const int *tasks, int n, int space) {
    long long *day = xmalloc((size_t)n * sizeof *day);
    for (int i = 0; i < n; i++) {
        day[i] = i == 0 ? 1 : day[i - 1] + 1;
        for (int j = i - 1; j >= imax(0, i - space); j--) {
            if (tasks[j] != tasks[i]) continue;
            day[i] = lmax(day[i], day[j] + space + 1);
            break;
        }
    }
    long long result = day[n - 1];
    free(day);
    return result;
}
