#ifndef MAX_EVENTS_ATTENDED_H
#define MAX_EVENTS_ATTENDED_H

/* An event {start, end} can be attended on any one of its days; one event per day. Returns how many can be attended. */
int max_events(int (*events)[2], int n);

#endif
