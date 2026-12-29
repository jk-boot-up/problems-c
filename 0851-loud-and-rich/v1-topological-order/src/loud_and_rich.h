#ifndef LOUD_AND_RICH_H
#define LOUD_AND_RICH_H

/*
 * Each pair {a, b} says that a has more money than b. Writes to answer[i], for each of the n people, the one with the
 * smallest quiet value among i and all who certainly have more money.
 */
void loud_and_rich(int (*richer)[2], int count, const int *quiet, int n, int *answer);

#endif
