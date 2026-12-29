#ifndef TOTAL_COST_TO_HIRE_H
#define TOTAL_COST_TO_HIRE_H

/*
 * Hires k of the n workers one after the other: each time the cheapest one of the first and the last `candidates` workers
 * who are left, the one further ahead if two cost the same. Returns the sum of their costs.
 */
long long total_cost(const int *costs, int n, int k, int candidates);

#endif
