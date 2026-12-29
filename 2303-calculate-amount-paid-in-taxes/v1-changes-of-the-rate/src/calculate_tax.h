#ifndef CALCULATE_TAX_H
#define CALCULATE_TAX_H

/*
 * Each of the n brackets {upper, percent} taxes the part of the income between the upper limit before it and its own one.
 * Returns the total tax. The last upper limit is not below the income.
 */
double calculate_tax(int (*brackets)[2], int n, int income);

#endif
