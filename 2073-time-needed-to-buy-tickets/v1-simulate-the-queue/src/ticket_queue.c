#include "ticket_queue.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int time_required_to_buy(const int *tickets, int n, int k) {
    int *left = copy_ints(tickets, n), *queue = xmalloc((size_t)n * sizeof *queue); /* a ring of at most n people */
    int head = 0, size = n, time = 0;
    for (int i = 0; i < n; i++) queue[i] = i;
    while (left[k] > 0) {
        int i = queue[head];
        head = (head + 1) % n;
        size--;
        time++;
        if (--left[i] > 0) queue[(head + size++) % n] = i;
    }
    free(left);
    free(queue);
    return time;
}
