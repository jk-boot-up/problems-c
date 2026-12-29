#ifndef MINIMUM_EFFORT_H
#define MINIMUM_EFFORT_H

/*
 * Task {cost, minimum} uses up cost of your energy and can only start with at least minimum. Returns the smallest energy at
 * the start with which all n tasks can be done in some order.
 */
int minimum_effort(int (*tasks)[2], int n);

#endif
