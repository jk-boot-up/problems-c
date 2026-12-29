#ifndef HIDDEN_SEQUENCES_H
#define HIDDEN_SEQUENCES_H

/*
 * differences holds the n differences between neighbours of a hidden sequence. Returns how many such sequences have only
 * numbers from lower to upper.
 */
int number_of_arrays(const int *differences, int n, int lower, int upper);

#endif
