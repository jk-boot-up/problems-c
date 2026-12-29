#ifndef REDUNDANT_CONNECTION_H
#define REDUNDANT_CONNECTION_H

/* The n edges join the nodes 1 to n and close one circle. Returns the index of the last edge that can be removed to open it. */
int find_redundant_connection(int (*edges)[2], int n);

#endif
