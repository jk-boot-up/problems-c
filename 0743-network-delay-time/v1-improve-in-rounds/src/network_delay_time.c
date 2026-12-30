#include "network_delay_time.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int network_delay_time(int (*times)[3], int count, int n, int k) {
    int unknown = INT_MAX / 2;
    int *arrival = xmalloc((size_t)(n + 1) * sizeof *arrival);
    for (int i = 0; i <= n; i++) arrival[i] = unknown;
    arrival[k] = 0;
    bool changed = true;
    while (changed) {
        changed = false;
        for (int i = 0; i < count; i++) {
            const int *t = times[i];
            if (arrival[t[0]] + t[2] >= arrival[t[1]]) continue;
            arrival[t[1]] = arrival[t[0]] + t[2];
            changed = true;
        }
    }
    int last = 0;
    for (int i = 1; i <= n; i++) last = imax(last, arrival[i]);
    free(arrival);
    return last >= unknown ? -1 : last;
}
