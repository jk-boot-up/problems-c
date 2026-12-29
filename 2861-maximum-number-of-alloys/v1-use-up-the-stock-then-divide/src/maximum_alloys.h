#ifndef MAXIMUM_ALLOYS_H
#define MAXIMUM_ALLOYS_H

/*
 * Machine i needs composition[i][j] units of metal j for one alloy. There are stock[j] units, and more cost cost[j] each.
 * Returns the most alloys that one of the k machines can make within the budget.
 */
int max_number_of_alloys(int n, int k, int budget, int composition[k][n], const int *stock, const int *cost);

#endif
