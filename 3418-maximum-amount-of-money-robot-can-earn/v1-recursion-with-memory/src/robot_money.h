#ifndef ROBOT_MONEY_H
#define ROBOT_MONEY_H

/*
 * A robot goes from the upper left to the lower right cell, only right and down, and gets the coins of each cell; negative
 * numbers are robbers, and two of them can be ignored. Returns the largest possible profit, which can be negative.
 */
int maximum_amount(int m, int n, int coins[m][n]);

#endif
