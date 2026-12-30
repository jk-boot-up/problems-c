//// h
/*
 * Chooses at most k of n engineers. The performance of a team is the sum of the speeds times the lowest efficiency. Returns
 * the best performance, modulo 1,000,000,007.
 */
int max_performance(int n, const int *speed, const int *efficiency, int k);
//// v1
int max_performance(int n, const int *speed, const int *efficiency, int k) {
    int *speeds = xmalloc((size_t)n * sizeof *speeds);
    long long best = 0;
    for (int i = 0; i < n; i++) {
        int size = 0;
        for (int j = 0; j < n; j++) {
            if (efficiency[j] >= efficiency[i]) speeds[size++] = speed[j];
        }
        sort_ints(speeds, size);
        long long sum = 0;
        for (int j = imax(0, size - k); j < size; j++) sum += speeds[j];
        best = lmax(best, sum * efficiency[i]);
    }
    free(speeds);
    return (int)(best % 1000000007);
}
//// v2
int max_performance(int n, const int *speed, const int *efficiency, int k) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order); /* {-efficiency, speed}: the most efficient first */
    for (int i = 0; i < n; i++) {
        order[i][0] = -efficiency[i];
        order[i][1] = speed[i];
    }
    qsort(order, (size_t)n, sizeof *order, cmp_first);
    Heap team = {0}; /* the slowest on top */
    long long sum = 0, best = 0;
    for (int i = 0; i < n; i++) {
        heap_push(&team, order[i][1], 0, 0);
        sum += order[i][1];
        if (team.len > k) sum -= heap_pop(&team).key;
        best = lmax(best, sum * -order[i][0]);
    }
    free(order);
    heap_free(&team);
    return (int)(best % 1000000007);
}
//// test
TEST(examples) {
    int speed[] = {2, 10, 3, 1, 5, 8}, efficiency[] = {5, 4, 3, 9, 7, 2};
    CHECK_INT(60, max_performance(6, speed, efficiency, 2));
    CHECK_INT(68, max_performance(6, speed, efficiency, 3));
    CHECK_INT(72, max_performance(6, speed, efficiency, 4));
}
