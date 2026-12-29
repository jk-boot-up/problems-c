#include "orders_in_backlog.h"

#include "heap.h"
#include "util.h"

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
