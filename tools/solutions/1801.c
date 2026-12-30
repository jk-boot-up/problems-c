//// h
/*
 * Each of the n orders is {price, amount, type}; type 0 buys, 1 sells. An order trades with the best orders of the other
 * type that wait, as long as the prices match; the rest waits. Returns the amount that waits in the end, modulo 10^9 + 7.
 */
int get_number_of_backlog_orders(int (*orders)[3], int n);
//// v1
/* Returns the index of the waiting order with the best price for this one, or -1. */
static int best_partner(int (*waiting)[3], int size, const int *order) {
    int sign = order[2] == 0 ? 1 : -1, best = -1; /* for sellers, compare the other way round */
    for (int i = 0; i < size; i++) {
        if (waiting[i][2] == order[2] || sign * (order[0] - waiting[i][0]) < 0) continue;
        if (best < 0 || sign * (waiting[best][0] - waiting[i][0]) > 0) best = i;
    }
    return best;
}

int get_number_of_backlog_orders(int (*orders)[3], int n) {
    int (*waiting)[3] = xmalloc((size_t)n * sizeof *waiting), size = 0;
    for (int i = 0; i < n; i++) {
        int order[] = {orders[i][0], orders[i][1], orders[i][2]}, best;
        while (order[1] > 0 && (best = best_partner(waiting, size, order)) >= 0) {
            int traded = imin(order[1], waiting[best][1]);
            order[1] -= traded;
            waiting[best][1] -= traded;
            if (waiting[best][1] == 0) memcpy(waiting[best], waiting[--size], sizeof *waiting);
        }
        if (order[1] > 0) memcpy(waiting[size++], order, sizeof order);
    }
    long long total = 0;
    for (int i = 0; i < size; i++) total += waiting[i][1];
    free(waiting);
    return (int)(total % 1000000007);
}
//// v2
int get_number_of_backlog_orders(int (*orders)[3], int n) {
    Heap waiting[2] = {{0}}; /* buyers with the highest price and sellers with the lowest price on top */
    for (int i = 0; i < n; i++) {
        int type = orders[i][2], sign = type == 0 ? -1 : 1;
        long long price = orders[i][0], left = orders[i][1];
        Heap *others = &waiting[1 - type];
        while (left > 0 && others->len > 0 && heap_top(others).key <= -sign * price) {
            HeapItem best = heap_pop(others);
            long long traded = lmin(left, best.value);
            left -= traded;
            if (best.value > traded) heap_push(others, best.key, 0, best.value - traded);
        }
        if (left > 0) heap_push(&waiting[type], sign * price, 0, left);
    }
    long long total = 0;
    for (int type = 0; type < 2; type++) {
        while (waiting[type].len > 0) total += heap_pop(&waiting[type]).value;
        heap_free(&waiting[type]);
    }
    return (int)(total % 1000000007);
}
//// test
TEST(examples) {
    CHECK_INT(6, get_number_of_backlog_orders(ROWS(3, {10, 5, 0}, {15, 2, 1}, {25, 1, 1}, {30, 4, 0})));
    CHECK_INT(999999984, get_number_of_backlog_orders(ROWS(3, {7, 1000000000, 1}, {15, 3, 0}, {5, 999999995, 0}, {5, 1, 1})));
    CHECK_INT(0, get_number_of_backlog_orders(ROWS(3, {5, 3, 0}, {5, 3, 1})));
}
