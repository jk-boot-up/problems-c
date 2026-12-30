#include "max_team_performance.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

int max_performance(int n, const int *speed, const int *efficiency, int k) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order); /* {-efficiency, speed}: the most efficient first */
    for (int i = 0; i < n; i++) {
        order[i][0] = -efficiency[i];
        order[i][1] = speed[i];
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    Heap team = {0}; /* the slowest on top */
    long long sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        heap_push(&team, order[i][1], 0, 0);
        sum += order[i][1];
        if (team.len > k) sum -= heap_pop(&team).key;
        best = lmax(best, sum * -order[i][0]);
    }
    free(order);
    heap_free(&team);
    return (int)(best % 1000000007);
}
