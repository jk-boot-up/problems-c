#include "stock_spanner.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct StockSpanner {
    Vec prices;
};

StockSpanner *stock_spanner_create(void) { return xcalloc(1, sizeof(StockSpanner)); }

int stock_spanner_next(StockSpanner *s, int price) {
    vec_push(&s->prices, price);
    int span = 0;
    for (int i = s->prices.len - 1; i >= 0 && s->prices.data[i] <= price; i--) span++;
    return span;
}

void stock_spanner_free(StockSpanner *s) {
    vec_free(&s->prices);
    free(s);
}
