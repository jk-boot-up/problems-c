#ifndef EVENTS_BY_VALUE_H
#define EVENTS_BY_VALUE_H

/*
 * Each of the n events is {first day, last day, value}. Attends at most k events, never two on the same day. Returns the
 * largest sum of their values.
 */
int max_value(int (*events)[3], int n, int k);

#endif
