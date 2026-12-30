#include "single_threaded_cpu.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

void get_order(int (*tasks)[2], int n, int *order) {
    int (*arrivals)[2] = xmalloc((size_t)n * sizeof *arrivals), next = 0; /* {time, index} */
    for (int i = 0; i < n; i++) {
        arrivals[i][0] = tasks[i][0];
        arrivals[i][1] = i;
    }
    qsort(arrivals, (size_t)n, sizeof *arrivals, cmp_first);
    Heap ready = {0}; /* duration and index of the waiting tasks */
    long long time = 0;
    for (int done = 0; done < n;) {
        for (; next < n && arrivals[next][0] <= time; next++) {
            int task = arrivals[next][1];
            heap_push(&ready, tasks[task][1], task, 0);
        }
        if (ready.len == 0) { /* nothing to do yet */
            time = arrivals[next][0];
            continue;
        }
        HeapItem task = heap_pop(&ready);
        order[done++] = (int)task.key2;
        time += task.key;
    }
    free(arrivals);
    heap_free(&ready);
}
