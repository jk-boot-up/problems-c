#ifndef CONNECTABLE_SERVERS_H
#define CONNECTABLE_SERVERS_H

/*
 * The m edges {a, b, weight} form a tree of m + 1 servers. Writes for each server c to out how many pairs a < b of other
 * servers have distances to c that are divisible by signal_speed, with ways that share no edge.
 */
void count_pairs_of_connectable_servers(int (*edges)[3], int m, int signal_speed, int *out);

#endif
