#include "minimum_trip_time.h"

#include "heap.h"

long long minimum_time(const int *time, int n, int total_trips) {
    Heap ends = {0}; /* end of the current trip, and the time for a trip as value */
    for (int i = 0; i < n; i++) heap_push(&ends, time[i], 0, time[i]);
    long long now = 0;
    for (int trip = 0; trip < total_trips; trip++) {
        HeapItem bus = heap_pop(&ends);
        now = bus.key;
        heap_push(&ends, now + bus.value, 0, bus.value);
    }
    heap_free(&ends);
    return now;
}
