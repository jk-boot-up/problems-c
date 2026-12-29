#ifndef MAXIMUM_UNITS_ON_TRUCK_H
#define MAXIMUM_UNITS_ON_TRUCK_H

/* Each type is {number of boxes, units per box (at most 1,000)}. Returns the most units in at most truck_size boxes. */
int maximum_units(int (*types)[2], int n, int truck_size);

#endif
