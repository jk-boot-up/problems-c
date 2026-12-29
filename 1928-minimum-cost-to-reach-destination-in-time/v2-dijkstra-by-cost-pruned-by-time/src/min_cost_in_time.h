#ifndef MIN_COST_IN_TIME_H
#define MIN_COST_IN_TIME_H

/*
 * Each of the m roads {a, b, minutes} links two of the n cities in both directions. Every visit of city i costs fees[i].
 * Returns the lowest cost to get from city 0 to city n - 1 in at most max_time minutes, or -1.
 */
int min_cost(int max_time, int (*edges)[3], int m, const int *fees, int n);

#endif
