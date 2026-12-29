#ifndef BEST_CLOSING_TIME_H
#define BEST_CLOSING_TIME_H

/*
 * customers[i] is 'Y' if customers come in hour i, otherwise 'N'. Each open hour without customers and each closed hour with
 * customers costs 1. Returns the earliest hour at which closing the shop costs least.
 */
int best_closing_time(const char *customers);

#endif
