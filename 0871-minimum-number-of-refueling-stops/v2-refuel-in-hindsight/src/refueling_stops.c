#include "refueling_stops.h"

#include "heap.h"

int min_refuel_stops(int target, int start_fuel, int (*stations)[2], int n) {
    Heap passed = {0}; /* unused stations behind the car, the largest on top */
    long long reach = start_fuel;
    int stops = 0, i = 0;
    while (reach < target) {
        for (; i < n && stations[i][0] <= reach; i++) heap_push(&passed, -stations[i][1], 0, 0);
        if (passed.len == 0) break;
        reach -= heap_pop(&passed).key;
        stops++;
    }
    heap_free(&passed);
    return reach >= target ? stops : -1;
}
