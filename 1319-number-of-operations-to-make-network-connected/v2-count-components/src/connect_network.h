#ifndef CONNECT_NETWORK_H
#define CONNECT_NETWORK_H

/* Each pair is a cable between two of the computers 0 to n - 1. Returns how many cables must be moved to connect all, or -1. */
int make_connected(int n, int (*connections)[2], int count);

#endif
