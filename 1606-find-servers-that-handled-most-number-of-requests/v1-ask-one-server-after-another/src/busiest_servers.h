#ifndef BUSIEST_SERVERS_H
#define BUSIEST_SERVERS_H

#include "vec.h"

/*
 * Request i arrives at arrival[i] (rising) and takes load[i]. It goes to server i % k or, if this one is busy, to the next
 * free one in the circle; if there is none, it is dropped. Returns the servers with the most requests. The caller frees the
 * result.
 */
Vec busiest_servers(int k, const int *arrival, const int *load, int n);

#endif
