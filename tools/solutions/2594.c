//// h
/*
 * Mechanic i repairs k cars in ranks[i] * k * k minutes; all n work at the same time. Returns the fewest minutes to repair
 * all cars.
 */
long long repair_cars(const int *ranks, int n, int cars);
//// v1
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
//// v2
long long repair_cars(const int *ranks, int n, int cars) {
    long long lo = 1, hi = (long long)ranks[0] * cars * cars;
    while (lo < hi) {
        long long time = lo + (hi - lo) / 2, repaired = 0;
        for (int i = 0; i < n; i++) repaired += (long long)sqrt((double)(time / ranks[i]));
        if (repaired >= cars) hi = time; else lo = time + 1;
    }
    return lo;
}
//// test
TEST(examples) {
    CHECK_INT(16, repair_cars(INTS(4, 2, 3, 1), 10));
    CHECK_INT(16, repair_cars(INTS(5, 1, 8), 6));
    CHECK_INT(100000000000000, repair_cars(INTS(100), 1000000));
}
