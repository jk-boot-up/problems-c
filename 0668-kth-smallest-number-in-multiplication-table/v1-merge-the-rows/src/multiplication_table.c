#include "multiplication_table.h"

#include "heap.h"

int find_kth_number(int m, int n, int k) {
    Heap next = {0}; /* the next entry of each row, and the row as value */
    int entry = 0;
    for (int i = 1; i <= m; i++) heap_push(&next, i, 0, i);
    while (k-- > 0) {
        HeapItem e = heap_pop(&next);
        entry = (int)e.key;
        if (e.key + e.value <= e.value * n) heap_push(&next, e.key + e.value, 0, e.value);
    }
    heap_free(&next);
    return entry;
}
