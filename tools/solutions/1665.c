//// h
/*
 * Task {cost, minimum} uses up cost of your energy and can only start with at least minimum. Returns the smallest energy at
 * the start with which all n tasks can be done in some order.
 */
int minimum_effort(int (*tasks)[2], int n);
//// v1
/* The task with the smallest reserve (minimum - cost) first. */
static int by_reserve(const void *a, const void *b) {
    const int *x = a, *y = b;
    return (x[1] - x[0]) - (y[1] - y[0]);
}

int minimum_effort(int (*tasks)[2], int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order), need = 0;
    memcpy(order, tasks, (size_t)n * sizeof *order);
    qsort(order, (size_t)n, sizeof *order, by_reserve);
    for (int i = 0; i < n; i++) need = imax(order[i][1], need + order[i][0]);
    free(order);
    return need;
}
//// v2
/* The task with the largest reserve (minimum - cost) first. */
static int by_reserve(const void *a, const void *b) {
    const int *x = a, *y = b;
    return (y[1] - y[0]) - (x[1] - x[0]);
}

int minimum_effort(int (*tasks)[2], int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order), initial = 0, energy = 0;
    memcpy(order, tasks, (size_t)n * sizeof *order);
    qsort(order, (size_t)n, sizeof *order, by_reserve);
    for (int i = 0; i < n; i++) {
        if (energy < order[i][1]) {
            initial += order[i][1] - energy;
            energy = order[i][1];
        }
        energy -= order[i][0];
    }
    free(order);
    return initial;
}
//// test
TEST(examples) {
    CHECK_INT(8, minimum_effort(ROWS(2, {1, 2}, {2, 4}, {4, 8})));
    CHECK_INT(32, minimum_effort(ROWS(2, {1, 3}, {2, 4}, {10, 11}, {10, 12}, {8, 9})));
    CHECK_INT(27, minimum_effort(ROWS(2, {1, 7}, {2, 8}, {3, 9}, {4, 10}, {5, 11}, {6, 12})));
}
