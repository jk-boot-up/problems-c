#ifndef DAYS_FOR_BOUQUETS_H
#define DAYS_FOR_BOUQUETS_H

/* Flower i blooms on day bloom_day[i]; a bouquet needs k neighbouring flowers. Returns the first day with m bouquets, or -1. */
int min_days(const int *bloom_day, int n, int m, int k);

#endif
