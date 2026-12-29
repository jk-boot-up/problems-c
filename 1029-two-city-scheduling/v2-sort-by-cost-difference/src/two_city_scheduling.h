#ifndef TWO_CITY_SCHEDULING_H
#define TWO_CITY_SCHEDULING_H

/* Person i can fly to city A for costs[i][0] or to B for costs[i][1]; half of the n people go to each. Returns the lowest total. */
int two_city_sched_cost(int (*costs)[2], int n);

#endif
