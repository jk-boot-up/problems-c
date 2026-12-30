#include "meeting_rooms_iii.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

int most_booked(int n, int (*meetings)[2], int m) {
    int (*sorted)[2] = xmalloc((size_t)m * sizeof *sorted), *count = xcalloc((size_t)n, sizeof *count), best = 0;
    memcpy(sorted, meetings, (size_t)m * sizeof *sorted);
    qsort(sorted, (size_t)m, sizeof *sorted, cmp_first);
    Heap idle = {0}, busy = {0}; /* room; end time and room */
    for (int r = 0; r < n; r++) heap_push(&idle, r, 0, 0);
    for (int i = 0; i < m; i++) {
        long long start = sorted[i][0], end = sorted[i][1];
        while (busy.len > 0 && heap_top(&busy).key <= start) heap_push(&idle, heap_pop(&busy).key2, 0, 0);
        int room;
        if (idle.len > 0) {
            room = (int)heap_pop(&idle).key;
        } else {
            HeapItem first = heap_pop(&busy);
            room = (int)first.key2;
            end += first.key - start;
        }
        count[room]++;
        heap_push(&busy, end, room, 0);
    }
    for (int r = 1; r < n; r++) {
        if (count[r] > count[best]) best = r;
    }
    free(sorted);
    free(count);
    heap_free(&idle);
    heap_free(&busy);
    return best;
}
