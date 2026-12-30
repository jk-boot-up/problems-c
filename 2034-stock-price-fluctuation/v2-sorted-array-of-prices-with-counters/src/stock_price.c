#include "stock_price.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

struct StockPrice {
    HashMap price_at;
    int (*prices)[2]; /* {price, number of timestamps}, sorted by price */
    int size, capacity, latest;
};

StockPrice *stock_price_create(void) { return xcalloc(1, sizeof(StockPrice)); }

/* Changes the number of timestamps with this price by 1 or -1. */
static void count_price(StockPrice *s, int price, int by) {
    int lo = 0, hi = s->size;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (s->prices[mid][0] < price) lo = mid + 1; else hi = mid;
    }
    if (lo == s->size || s->prices[lo][0] != price) { /* a new price */
        if (s->size == s->capacity) {
            s->capacity = 2 * s->capacity + 8;
            s->prices = xrealloc(s->prices, (size_t)s->capacity * sizeof *s->prices);
        }
        memmove(s->prices + lo + 1, s->prices + lo, (size_t)(s->size++ - lo) * sizeof *s->prices);
        s->prices[lo][0] = price;
        s->prices[lo][1] = 0;
    }
    s->prices[lo][1] += by;
    if (s->prices[lo][1] == 0) memmove(s->prices + lo, s->prices + lo + 1, (size_t)(--s->size - lo) * sizeof *s->prices);
}

void stock_price_update(StockPrice *s, int timestamp, int price) {
    const long long *old = map_find(&s->price_at, timestamp);
    if (old) count_price(s, (int)*old, -1);
    map_put(&s->price_at, timestamp, price);
    count_price(s, price, 1);
    s->latest = imax(s->latest, timestamp);
}

int stock_price_current(const StockPrice *s) { return (int)map_get(&s->price_at, s->latest, 0); }

int stock_price_maximum(StockPrice *s) { return s->prices[s->size - 1][0]; }

int stock_price_minimum(StockPrice *s) { return s->prices[0][0]; }

void stock_price_free(StockPrice *s) {
    map_free(&s->price_at);
    free(s->prices);
    free(s);
}
