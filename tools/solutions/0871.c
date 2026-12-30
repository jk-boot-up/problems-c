//// h
/*
 * A car uses one litre per mile. Each of the n stations is {position, litres}, in ascending order. Returns the fewest stops
 * to get to target, or -1.
 */
int min_refuel_stops(int target, int start_fuel, int (*stations)[2], int n);
//// v1
int min_refuel_stops(int target, int start_fuel, int (*stations)[2], int n) {
    long long *far = xcalloc((size_t)n + 1, sizeof *far); /* how far the car gets with k stops */
    far[0] = start_fuel;
    for (int i = 0; i < n; i++) {
        for (int k = i; k >= 0; k--) {
            if (far[k] >= stations[i][0]) far[k + 1] = lmax(far[k + 1], far[k] + stations[i][1]);
        }
    }
    int stops = 0;
    while (stops <= n && far[stops] < target) stops++;
    free(far);
    return stops <= n ? stops : -1;
}
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(0, min_refuel_stops(1, 1, NULL, 0));
    CHECK_INT(-1, min_refuel_stops(100, 1, ROWS(2, {10, 100})));
    CHECK_INT(2, min_refuel_stops(100, 10, ROWS(2, {10, 60}, {20, 30}, {30, 30}, {60, 40})));
    CHECK_INT(-1, min_refuel_stops(1000, 83, ROWS(2, {25, 27}, {36, 187}, {140, 186}, {378, 6}, {492, 202}, {517, 89},
                                                  {579, 234}, {673, 86}, {808, 53}, {954, 49})));
}
