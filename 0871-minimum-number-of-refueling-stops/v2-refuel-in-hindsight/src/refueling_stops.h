#ifndef REFUELING_STOPS_H
#define REFUELING_STOPS_H

/*
 * A car uses one litre per mile. Each of the n stations is {position, litres}, in ascending order. Returns the fewest stops
 * to get to target, or -1.
 */
int min_refuel_stops(int target, int start_fuel, int (*stations)[2], int n);

#endif
