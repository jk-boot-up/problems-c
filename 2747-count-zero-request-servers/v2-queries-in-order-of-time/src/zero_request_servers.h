#ifndef ZERO_REQUEST_SERVERS_H
#define ZERO_REQUEST_SERVERS_H

/*
 * Each of the m logs {server, time} is a request to one of the servers 1 to n. Writes for each of the count queries how many
 * servers got no request from time query - x to query to out.
 */
void count_servers(int n, int (*logs)[2], int m, int x, const int *queries, int count, int *out);

#endif
