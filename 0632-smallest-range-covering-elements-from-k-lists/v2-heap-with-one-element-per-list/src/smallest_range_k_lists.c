#include "smallest_range_k_lists.h"

#include <limits.h>
#include <stdbool.h>

#include "heap.h"
#include "util.h"
#include "vec.h"

void smallest_range(const Vec *lists, int k, int range[2]) {
    Heap heap = {0}; /* the current number of each list, its list and its index */
    int max = INT_MIN;
    for (int i = 0; i < k; i++) {
        heap_push(&heap, lists[i].data[0], i, 0);
        max = imax(max, lists[i].data[0]);
    }
    range[0] = (int)heap_top(&heap).key;
    range[1] = max;
    while (true) {
        HeapItem min = heap_pop(&heap);
        if (max - min.key < (long long)range[1] - range[0]) {
            range[0] = (int)min.key;
            range[1] = max;
        }
        const Vec *list = &lists[min.key2];
        long long next = min.value + 1;
        if (next == list->len) break; /* no number of this list is left */
        heap_push(&heap, list->data[next], min.key2, next);
        max = imax(max, list->data[next]);
    }
    heap_free(&heap);
}
