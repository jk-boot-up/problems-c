#ifndef STOCK_SPANNER_H
#define STOCK_SPANNER_H

/* Receives a price per day. Release it with stock_spanner_free. */
typedef struct StockSpanner StockSpanner;

StockSpanner *stock_spanner_create(void);
/* Returns for how many days in a row, up to today, the price was not above today's price. */
int stock_spanner_next(StockSpanner *s, int price);
void stock_spanner_free(StockSpanner *s);

#endif
