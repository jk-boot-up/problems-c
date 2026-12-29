#ifndef RECENT_COUNTER_H
#define RECENT_COUNTER_H

/* Counts calls. Release it with recent_counter_free. */
typedef struct RecentCounter RecentCounter;

RecentCounter *recent_counter_create(void);
/* Adds a call at time t, later than all before, and returns the number of calls from t - 3000 to t. */
int recent_counter_ping(RecentCounter *r, int t);
void recent_counter_free(RecentCounter *r);

#endif
