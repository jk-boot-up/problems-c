//// h
/* Receives a price per day. Release it with stock_spanner_free. */
typedef struct StockSpanner StockSpanner;

StockSpanner *stock_spanner_create(void);
/* Returns for how many days in a row, up to today, the price was not above today's price. */
int stock_spanner_next(StockSpanner *s, int price);
void stock_spanner_free(StockSpanner *s);
//// v1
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
//// v2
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
//// test
TEST(example) {
    StockSpanner *s = stock_spanner_create();
    int prices[] = {100, 80, 60, 70, 60, 75, 85}, spans[] = {1, 1, 1, 2, 1, 4, 6};
    for (int i = 0; i < 7; i++) CHECK_INT(spans[i], stock_spanner_next(s, prices[i]));
    stock_spanner_free(s);
}
