#ifndef CITY_WITH_FEWEST_NEIGHBORS_H
#define CITY_WITH_FEWEST_NEIGHBORS_H

/*
 * Each of the m roads {a, b, length} links two of the n cities. Returns the city from which the fewest others are at most
 * distance_threshold away; of several the one with the largest number.
 */
int find_the_city(int n, int (*edges)[3], int m, int distance_threshold);

#endif
