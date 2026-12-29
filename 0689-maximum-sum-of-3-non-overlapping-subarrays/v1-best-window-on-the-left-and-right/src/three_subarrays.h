#ifndef THREE_SUBARRAYS_H
#define THREE_SUBARRAYS_H

/*
 * Writes the start indices of three windows of length k that do not overlap and have the largest total sum to out; if there
 * are several choices, the alphabetically first one. n is at least 3 * k, and all numbers are positive.
 */
void max_sum_of_three_subarrays(const int *nums, int n, int k, int out[3]);

#endif
