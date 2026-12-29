#include "process_tasks.h"

#include "heap.h"
#include "util.h"

void assign_tasks(const int *servers, int n, const int *tasks, int m, int *out) {
    Heap idle = {0}, busy = {0}; /* idle: weight and index; busy: finishing time, and index as value */
    long long time = 0;
    for (int i = 0; i < n; i++) heap_push(&idle, servers[i], i, 0);
    for (int j = 0; j < m; j++) {
        time = lmax(time, j);
        if (idle.len == 0) time = lmax(time, heap_top(&busy).key);
        while (busy.len > 0 && heap_top(&busy).key <= time) {
            long long i = heap_pop(&busy).value;
            heap_push(&idle, servers[i], i, 0);
        }
        out[j] = (int)heap_pop(&idle).key2;
        heap_push(&busy, time + tasks[j], 0, out[j]);
    }
    heap_free(&idle);
    heap_free(&busy);
}
