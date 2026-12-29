#ifndef BUS_ROUTES_H
#define BUS_ROUTES_H

#include "vec.h"

/* Bus i goes round and round between the stops routes[i]. Returns the fewest buses from source to target, or -1. */
int num_buses_to_destination(const Vec *routes, int n, int source, int target);

#endif
