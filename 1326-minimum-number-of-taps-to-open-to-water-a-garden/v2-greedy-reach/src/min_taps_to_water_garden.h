#ifndef MIN_TAPS_TO_WATER_GARDEN_H
#define MIN_TAPS_TO_WATER_GARDEN_H

/*
 * The garden goes from 0 to n; tap i (0 to n) waters everything from i - ranges[i] to i + ranges[i]. Returns the fewest taps
 * that water the whole garden, or -1.
 */
int min_taps(int n, const int *ranges);

#endif
