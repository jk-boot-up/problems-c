#include "stock_price.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"
#include "heap.h"
#include "util.h"

struct StockPrice {
    HashMap price_at;
    Heap highest, lowest; /* key: price (negative in highest), value: timestamp */
    int latest;
};

StockPrice *stock_price_create(void) { return xcalloc(1, sizeof(StockPrice)); }

void stock_price_update(StockPrice *s, int timestamp, int price) {
    map_put(&s->price_at, timestamp, price);
    heap_push(&s->highest, -price, 0, timestamp);
    heap_push(&s->lowest, price, 0, timestamp);
    s->latest = imax(s->latest, timestamp);
}

int stock_price_current(const StockPrice *s) { return (int)map_get(&s->price_at, s->latest, 0); }

/* Removes outdated records and returns the price on top. */
static int top(const StockPrice *s, Heap *heap) {
    while (map_get(&s->price_at, heap_top(heap).value, 0) != llabs(heap_top(heap).key)) heap_pop(heap);
    return (int)llabs(heap_top(heap).key);
}

int stock_price_maximum(StockPrice *s) { return top(s, &s->highest); }

int stock_price_minimum(StockPrice *s) { return top(s, &s->lowest); }

void stock_price_free(StockPrice *s) {
    map_free(&s->price_at);
    heap_free(&s->highest);
    heap_free(&s->lowest);
    free(s);
}
