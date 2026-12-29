#include "sell_colored_balls.h"

#include "heap.h"

int max_profit(const int *inventory, int n, int orders) {
    Heap piles = {0}; /* the largest on top */
    for (int i = 0; i < n; i++) heap_push(&piles, -inventory[i], 0, 0);
    long long total = 0;
    for (; orders > 0; orders--) {
        long long price = -heap_pop(&piles).key;
        total += price;
        if (price > 1) heap_push(&piles, -(price - 1), 0, 0);
    }
    heap_free(&piles);
    return (int)(total % 1000000007);
}
