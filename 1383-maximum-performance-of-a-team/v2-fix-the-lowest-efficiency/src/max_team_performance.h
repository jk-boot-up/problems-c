#ifndef MAX_TEAM_PERFORMANCE_H
#define MAX_TEAM_PERFORMANCE_H

/*
 * Chooses at most k of n engineers. The performance of a team is the sum of the speeds times the lowest efficiency. Returns
 * the best performance, modulo 1,000,000,007.
 */
int max_performance(int n, const int *speed, const int *efficiency, int k);

#endif
