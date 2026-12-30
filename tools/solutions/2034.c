//// h
/*
 * The prices of a stock at different times; a second record for the same time corrects the first one. The queries need at
 * least one record. Release it with stock_price_free.
 */
typedef struct StockPrice StockPrice;

StockPrice *stock_price_create(void);
void stock_price_update(StockPrice *s, int timestamp, int price);
/* Returns the price at the latest time. */
int stock_price_current(const StockPrice *s);
int stock_price_maximum(StockPrice *s);
int stock_price_minimum(StockPrice *s);
void stock_price_free(StockPrice *s);
//// v1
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
//// v2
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
//// sub
Sorted map of prices with counters => Sorted array of prices with counters
from a sorted multiset. => from a sorted array.
A `TreeMap` counts how many timestamps have each price: => A sorted array holds each price with the number of its timestamps; a binary search finds it:
The first and last keys are the extremes. => The first and the last price are the extremes.
**O(log n)** — per `update`, `maximum` and `minimum`; `current` takes O(1). => **O(n)** — per `update` in the worst case: the search takes O(log n), but a new price shifts the larger ones with `memmove`. All queries take O(1).
//// test
TEST(examples) {
    StockPrice *s = stock_price_create();
    stock_price_update(s, 1, 10);
    stock_price_update(s, 2, 5);
    CHECK_INT(5, stock_price_current(s));
    CHECK_INT(10, stock_price_maximum(s));
    stock_price_update(s, 1, 3);
    CHECK_INT(5, stock_price_maximum(s));
    stock_price_update(s, 4, 2);
    CHECK_INT(2, stock_price_minimum(s));
    stock_price_update(s, 4, 5);
    stock_price_update(s, 2, 4);
    CHECK_INT(5, stock_price_current(s));
    CHECK_INT(5, stock_price_maximum(s));
    CHECK_INT(3, stock_price_minimum(s));
    stock_price_free(s);
}

TEST(matches_scan) {
    StockPrice *s = stock_price_create();
    int price[41] = {0}, latest = 0;
    unsigned seed = 4;
    for (int i = 0; i < 1000; i++) {
        seed = seed * 1103515245u + 12345u;
        int time = 1 + (int)(seed / 65536 % 40);
        price[time] = 1 + (int)(seed / 4194304 % 100);
        latest = imax(latest, time);
        stock_price_update(s, time, price[time]);
        int min = 1000, max = 0;
        for (int t = 1; t <= 40; t++) {
            max = imax(max, price[t]);
            if (price[t] > 0) min = imin(min, price[t]);
        }
        CHECK_INT(price[latest], stock_price_current(s));
        CHECK_INT(max, stock_price_maximum(s));
        CHECK_INT(min, stock_price_minimum(s));
    }
    stock_price_free(s);
}
