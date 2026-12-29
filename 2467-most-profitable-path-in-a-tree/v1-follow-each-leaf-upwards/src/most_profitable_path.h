#ifndef MOST_PROFITABLE_PATH_H
#define MOST_PROFITABLE_PATH_H

/*
 * A tree has the nodes 0 to n - 1 and n - 1 edges. Alice walks from node 0 to a leaf, Bob from his node to node 0, one edge
 * per second. Who comes to a node first gets its amount (which can be negative); at the same time, each gets half. Returns
 * the largest amount for Alice.
 */
int most_profitable_path(int (*edges)[2], int bob, const int *amount, int n);

#endif
