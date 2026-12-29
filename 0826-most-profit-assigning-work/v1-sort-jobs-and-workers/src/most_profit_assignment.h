#ifndef MOST_PROFIT_ASSIGNMENT_H
#define MOST_PROFIT_ASSIGNMENT_H

/*
 * Each of the n jobs has a difficulty and a profit; each of the m workers does at most one job that is not too difficult,
 * and a job can be done by several. Returns the largest total profit.
 */
int max_profit_assignment(const int *difficulty, const int *profit, int n, const int *worker, int m);

#endif
