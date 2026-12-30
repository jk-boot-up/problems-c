#include "orders_in_backlog.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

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
