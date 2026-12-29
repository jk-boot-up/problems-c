#include "repair_cars.h"

#include "heap.h"

long long repair_cars(const int *ranks, int n, int cars) {
    Heap next = {0}; /* time with one more car, rank, number of cars then */
    for (int i = 0; i < n; i++) heap_push(&next, ranks[i], ranks[i], 1);
    long long time = 0;
    for (int i = 0; i < cars; i++) {
        HeapItem m = heap_pop(&next);
        time = m.key;
        m.value++;
        heap_push(&next, m.key2 * m.value * m.value, m.key2, m.value);
    }
    heap_free(&next);
    return time;
}
