#ifndef MIN_COST_FOR_TICKETS_H
#define MIN_COST_FOR_TICKETS_H

/*
 * days holds the n travel days in rising order; tickets for 1, 7 and 30 days in a row cost costs[0], costs[1] and costs[2].
 * Returns the lowest cost for all travel days.
 */
int mincost_tickets(const int *days, int n, const int costs[3]);

#endif
