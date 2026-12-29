#ifndef ORDERS_IN_BACKLOG_H
#define ORDERS_IN_BACKLOG_H

/*
 * Each of the n orders is {price, amount, type}; type 0 buys, 1 sells. An order trades with the best orders of the other
 * type that wait, as long as the prices match; the rest waits. Returns the amount that waits in the end, modulo 10^9 + 7.
 */
int get_number_of_backlog_orders(int (*orders)[3], int n);

#endif
