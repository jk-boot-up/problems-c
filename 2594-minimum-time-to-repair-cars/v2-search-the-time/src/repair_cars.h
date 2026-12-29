#ifndef REPAIR_CARS_H
#define REPAIR_CARS_H

/*
 * Mechanic i repairs k cars in ranks[i] * k * k minutes; all n work at the same time. Returns the fewest minutes to repair
 * all cars.
 */
long long repair_cars(const int *ranks, int n, int cars);

#endif
