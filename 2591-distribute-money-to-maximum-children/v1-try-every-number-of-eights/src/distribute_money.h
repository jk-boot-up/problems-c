#ifndef DISTRIBUTE_MONEY_H
#define DISTRIBUTE_MONEY_H

/*
 * Gives away all the money; every child gets at least 1 and nobody exactly 4. Returns the largest number of children who can
 * get exactly 8, or -1.
 */
int dist_money(int money, int children);

#endif
