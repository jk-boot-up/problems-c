#ifndef CHEAPEST_FLIGHTS_H
#define CHEAPEST_FLIGHTS_H

/*
 * Each row {from, to, price} is a flight between two of the n cities. Returns the lowest price from src to dst with at most
 * k stops, or -1.
 */
int find_cheapest_price(int n, int (*flights)[3], int count, int src, int dst, int k);

#endif
