#ifndef MINIMUM_TRIP_TIME_H
#define MINIMUM_TRIP_TIME_H

/* Bus i needs time[i] for a trip and starts the next one at once. Returns when total_trips trips are done in all. */
long long minimum_time(const int *time, int n, int total_trips);

#endif
