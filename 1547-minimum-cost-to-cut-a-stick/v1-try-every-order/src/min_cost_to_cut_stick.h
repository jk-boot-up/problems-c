#ifndef MIN_COST_TO_CUT_STICK_H
#define MIN_COST_TO_CUT_STICK_H

/*
 * A stick of length n is cut at the count places in cuts, in any order; each cut costs the length of the piece that is cut.
 * Returns the lowest total cost.
 */
int min_cost(int n, const int *cuts, int count);

#endif
