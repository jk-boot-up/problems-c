#ifndef TWO_BEST_EVENTS_H
#define TWO_BEST_EVENTS_H

/*
 * Each of the n events is {start, end, value}. Attends at most two events; the second one must start after the first one has
 * ended. Returns the largest sum of their values.
 */
int max_two_events(int (*events)[3], int n);

#endif
