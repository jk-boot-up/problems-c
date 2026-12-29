#ifndef WINDOW_X_SUM_H
#define WINDOW_X_SUM_H

/*
 * The x-sum of an array keeps only its x most frequent numbers (of equally frequent ones the larger) and adds up all their
 * copies. Writes the x-sums of the n - k + 1 contiguous parts of length k to out. All numbers are from 1 to 50.
 */
void find_x_sum(const int *nums, int n, int k, int x, int *out);

#endif
