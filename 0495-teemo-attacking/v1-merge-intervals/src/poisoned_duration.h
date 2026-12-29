#ifndef POISONED_DURATION_H
#define POISONED_DURATION_H

/*
 * Each attack, at the ascending times in time_series, poisons for duration seconds from then on. Returns the number of
 * poisoned seconds.
 */
int find_poisoned_duration(const int *time_series, int n, int duration);

#endif
