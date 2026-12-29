#ifndef REORDER_ROUTES_H
#define REORDER_ROUTES_H

/*
 * The n - 1 one-way roads {from, to} form a tree over the cities 0 to n - 1. Returns how many must be turned so that every
 * city can reach city 0.
 */
int min_reorder(int n, int (*connections)[2], int count);

#endif
