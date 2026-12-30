#include "stock_spanner.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

struct StockSpanner {
    Vec prices, spans; /* two parallel stacks; the prices fall from bottom to top */
};

StockSpanner *stock_spanner_create(void) { return xcalloc(1, sizeof(StockSpanner)); }

int stock_spanner_next(StockSpanner *s, int price) {
    int span = 1;
    while (s->prices.len > 0 && vec_top(&s->prices) <= price) {
        vec_pop(&s->prices);
        span += vec_pop(&s->spans);
    }
    vec_push(&s->prices, price);
    vec_push(&s->spans, span);
    return span;
}

void stock_spanner_free(StockSpanner *s) {
    vec_free(&s->prices);
    vec_free(&s->spans);
    free(s);
}
