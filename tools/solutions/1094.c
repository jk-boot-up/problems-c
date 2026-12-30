//// h
/* Each trip is {passengers, from, to} with places from 0 to 1,000. Returns whether the car never holds more than capacity. */
bool car_pooling(int (*trips)[3], int n, int capacity);
//// v1
bool car_pooling(int (*trips)[3], int n, int capacity) {
    for (int i = 0; i < n; i++) {
        int now = trips[i][1], passengers = 0;
        for (int j = 0; j < n; j++) {
            if (trips[j][1] <= now && now < trips[j][2]) passengers += trips[j][0];
        }
        if (passengers > capacity) return false;
    }
    return true;
}
//// v2
static int by_start(const void *a, const void *b) {
    return cmp_int((const int *)a + 1, (const int *)b + 1);
}

bool car_pooling(int (*trips)[3], int n, int capacity) {
    int (*sorted)[3] = xmalloc((size_t)n * sizeof *sorted), passengers = 0;
    Heap running = {0}; /* end and passengers of each running trip */
    memcpy(sorted, trips, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_start);
    for (int i = 0; i < n && passengers <= capacity; i++) {
        while (running.len > 0 && heap_top(&running).key <= sorted[i][1]) passengers -= (int)heap_pop(&running).value;
        passengers += sorted[i][0];
        heap_push(&running, sorted[i][2], 0, sorted[i][0]);
    }
    free(sorted);
    heap_free(&running);
    return passengers <= capacity;
}
//// v3
bool car_pooling(int (*trips)[3], int n, int capacity) {
    int change[1001] = {0}, load = 0; /* change of the number of passengers at each place */
    for (int i = 0; i < n; i++) {
        change[trips[i][1]] += trips[i][0];
        change[trips[i][2]] -= trips[i][0];
    }
    for (int place = 0; place <= 1000; place++) {
        load += change[place];
        if (load > capacity) return false;
    }
    return true;
}
//// test
TEST(examples) {
    CHECK(!car_pooling(ROWS(3, {2, 1, 5}, {3, 3, 7}), 4));
    CHECK(car_pooling(ROWS(3, {2, 1, 5}, {3, 3, 7}), 5));
    CHECK(car_pooling(ROWS(3, {2, 1, 5}, {3, 5, 7}), 3));
    CHECK(car_pooling(ROWS(3, {3, 2, 7}, {3, 7, 9}, {8, 3, 9}), 11));
}
