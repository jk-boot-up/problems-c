#ifndef EVALUATE_DIVISION_H
#define EVALUATE_DIVISION_H

/*
 * equations[i] = {a, b} means a / b = values[i]. Returns the value of every query {c, d}, which is c / d, or -1 if it is
 * unknown. The caller frees the array.
 */
double *calc_equation(char *const (*equations)[2], const double *values, int n, char *const (*queries)[2], int q);

#endif
