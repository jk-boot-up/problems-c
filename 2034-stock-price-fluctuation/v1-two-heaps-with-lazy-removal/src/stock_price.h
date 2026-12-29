#ifndef STOCK_PRICE_H
#define STOCK_PRICE_H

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

#endif
