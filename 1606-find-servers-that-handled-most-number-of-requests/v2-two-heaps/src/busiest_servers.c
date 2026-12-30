#include "busiest_servers.h"

#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"
#include "vec.h"

Vec busiest_servers(int k, const int *arrival, const int *load, int n) {
    Heap idle = {0}, busy = {0}; /* idle: number of the next request that asks for the server; busy: end time and server */
    int *handled = xcalloc((size_t)k, sizeof *handled), most = 0;
    for (int s = 0; s < k; s++) heap_push(&idle, s, 0, 0);
    for (int i = 0; i < n; i++) {
        while (busy.len > 0 && heap_top(&busy).key <= arrival[i]) {
            int s = (int)heap_pop(&busy).value;
            heap_push(&idle, i + (s - i % k + k) % k, 0, 0);
        }
        if (idle.len == 0) continue;
        int server = (int)(heap_pop(&idle).key % k);
        heap_push(&busy, (long long)arrival[i] + load[i], 0, server);
        most = imax(most, ++handled[server]);
    }
    Vec out = {0};
    for (int s = 0; s < k; s++) {
        if (handled[s] == most) vec_push(&out, s);
    }
    heap_free(&idle);
    heap_free(&busy);
    free(handled);
    return out;
}
