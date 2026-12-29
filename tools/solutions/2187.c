//// h
/* Bus i needs time[i] for a trip and starts the next one at once. Returns when total_trips trips are done in all. */
long long minimum_time(const int *time, int n, int total_trips);
//// v1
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
//// v2
long long minimum_time(const int *time, int n, int total_trips) {
    int fastest = INT_MAX;
    for (int i = 0; i < n; i++) fastest = imin(fastest, time[i]);
    long long lo = fastest, hi = (long long)fastest * total_trips;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2, trips = 0;
        for (int i = 0; i < n; i++) trips += mid / time[i];
        if (trips >= total_trips) hi = mid; else lo = mid + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(3, minimum_time(INTS(1, 2, 3), 5));
    CHECK_INT(2, minimum_time(INTS(2), 1));
    CHECK_INT(1000000, minimum_time(INTS(10000000, 1000), 1000));
    CHECK_INT(25, minimum_time(INTS(5, 10, 10), 9));
}
