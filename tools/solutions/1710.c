//// h
/* Each type is {number of boxes, units per box (at most 1,000)}. Returns the most units in at most truck_size boxes. */
int maximum_units(int (*types)[2], int n, int truck_size);
//// v1
static int most_units_first(const void *a, const void *b) {
    return cmp_int((const int *)b + 1, (const int *)a + 1);
}

int maximum_units(int (*types)[2], int n, int truck_size) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), units = 0;
    memcpy(sorted, types, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, most_units_first);
    for (int i = 0; i < n; i++) {
        int boxes = imin(sorted[i][0], truck_size);
        units += boxes * sorted[i][1];
        truck_size -= boxes;
    }
    free(sorted);
    return units;
}
//// v2
int maximum_units(int (*types)[2], int n, int truck_size) {
    int boxes[1001] = {0}, units = 0; /* boxes[u] = number of boxes with u units */
    for (int i = 0; i < n; i++) boxes[types[i][1]] += types[i][0];
    for (int u = 1000; u >= 1 && truck_size > 0; u--) {
        int take = imin(truck_size, boxes[u]);
        units += take * u;
        truck_size -= take;
    }
    return units;
}
//// test
TEST(examples) {
    CHECK_INT(8, maximum_units(ROWS(2, {1, 3}, {2, 2}, {3, 1}), 4));
    CHECK_INT(91, maximum_units(ROWS(2, {5, 10}, {2, 5}, {4, 7}, {3, 9}), 10));
    CHECK_INT(10, maximum_units(ROWS(2, {1, 3}, {2, 2}, {3, 1}), 100));
}
