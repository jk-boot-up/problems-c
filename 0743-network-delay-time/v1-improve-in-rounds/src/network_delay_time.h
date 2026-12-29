#ifndef NETWORK_DELAY_TIME_H
#define NETWORK_DELAY_TIME_H

/*
 * Each row {u, v, w} is a one-way line from node u to node v with delay w; nodes are 1 to n. Returns when a signal from node
 * k has reached every node, or -1.
 */
int network_delay_time(int (*times)[3], int count, int n, int k);

#endif
