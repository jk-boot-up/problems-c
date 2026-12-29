#ifndef COUPLES_HOLDING_HANDS_H
#define COUPLES_HOLDING_HANDS_H

/*
 * n people sit in a row of n / 2 sofas with two seats. The persons 2 * i and 2 * i + 1 are a couple. Returns the fewest swaps
 * of two people until all couples share a sofa.
 */
int min_swaps_couples(const int *row, int n);

#endif
