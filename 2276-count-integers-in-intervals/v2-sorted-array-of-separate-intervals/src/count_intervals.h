#ifndef COUNT_INTERVALS_H
#define COUNT_INTERVALS_H

/* A set of intervals of whole numbers. Release it with count_intervals_free. */
typedef struct CountIntervals CountIntervals;

CountIntervals *count_intervals_create(void);
/* Adds the interval from left to right, both included. */
void count_intervals_add(CountIntervals *c, int left, int right);
/* Returns how many numbers lie in at least one interval. */
int count_intervals_count(const CountIntervals *c);
void count_intervals_free(CountIntervals *c);

#endif
