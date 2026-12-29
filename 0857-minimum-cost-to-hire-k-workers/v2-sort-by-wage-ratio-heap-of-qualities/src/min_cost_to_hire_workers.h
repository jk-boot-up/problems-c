#ifndef MIN_COST_TO_HIRE_WORKERS_H
#define MIN_COST_TO_HIRE_WORKERS_H

/*
 * Hires k of the n workers. All are paid in the same ratio to their quality, and each gets at least the own wage. Returns
 * the lowest total cost.
 */
double mincost_to_hire_workers(const int *quality, const int *wage, int n, int k);

#endif
