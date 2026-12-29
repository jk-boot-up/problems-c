#ifndef MINIMUM_COST_WALK_H
#define MINIMUM_COST_WALK_H

/*
 * Each of the m edges is {a, b, weight}. A walk may use edges again and costs the bitwise AND of its weights. Writes the
 * lowest cost of a walk between both nodes of each of the count queries to out, or -1 if there is none.
 */
void minimum_cost(int n, int (*edges)[3], int m, int (*query)[2], int count, int *out);

#endif
