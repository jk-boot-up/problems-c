#include "max_running_time.h"

#include <stdlib.h>

#include "util.h"

long long max_run_time(int n, const int *batteries, int count) {
    int *sorted = copy_ints(batteries, count);
    sort_ints(sorted, count);
    long long sum = 0;
    for (int i = 0; i < count; i++) sum += sorted[i];
    for (int i = count - 1; sorted[i] > sum / n; i--) { /* runs one computer all the time */
        sum -= sorted[i];
        n--;
    }
    free(sorted);
    return sum / n;
}
