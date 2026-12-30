//// h
/* Person i can fly to city A for costs[i][0] or to B for costs[i][1]; half of the n people go to each. Returns the lowest total. */
int two_city_sched_cost(int (*costs)[2], int n);
//// v1
int two_city_sched_cost(int (*costs)[2], int n) {
    int half = n / 2;
    int *best = xmalloc((size_t)(half + 1) * sizeof *best); /* best[a]: lowest total with a people in A so far */
    best[0] = 0;
    for (int a = 1; a <= half; a++) best[a] = INT_MAX / 2; /* not possible yet */
    for (int i = 0; i < n; i++) {
        for (int a = imin(half, i + 1); a >= 0; a--) {
            int to_b = i - a < half ? best[a] + costs[i][1] : INT_MAX / 2;
            int to_a = a > 0 ? best[a - 1] + costs[i][0] : INT_MAX / 2;
            best[a] = imin(INT_MAX / 2, imin(to_a, to_b));
        }
    }
    int result = best[half];
    free(best);
    return result;
}
//// v2
/* First those who save the most by going to A. */
static int by_difference(const void *a, const void *b) {
    const int *p = a, *q = b;
    int x = p[0] - p[1], y = q[0] - q[1];
    return cmp_int(&x, &y);
}

int two_city_sched_cost(int (*costs)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), total = 0;
    memcpy(sorted, costs, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_difference);
    for (int i = 0; i < n; i++) total += sorted[i][i < n / 2 ? 0 : 1];
    free(sorted);
    return total;
}
//// test
TEST(examples) {
    CHECK_INT(110, two_city_sched_cost(ROWS(2, {10, 20}, {30, 200}, {400, 50}, {30, 20})));
    CHECK_INT(1859, two_city_sched_cost(ROWS(2, {259, 770}, {448, 54}, {926, 667}, {184, 139}, {840, 118}, {577, 469})));
    CHECK_INT(3086, two_city_sched_cost(ROWS(2, {515, 563}, {451, 713}, {537, 709}, {343, 819}, {855, 779}, {457, 60}, {650, 359}, {631, 42})));
}
