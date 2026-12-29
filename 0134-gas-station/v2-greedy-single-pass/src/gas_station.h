#ifndef GAS_STATION_H
#define GAS_STATION_H

/* Returns the station from which a full circle is possible, or -1. */
int can_complete_circuit(const int *gas, const int *cost, int n);

#endif
