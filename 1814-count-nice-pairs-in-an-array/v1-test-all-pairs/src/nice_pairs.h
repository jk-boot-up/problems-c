#ifndef NICE_PAIRS_H
#define NICE_PAIRS_H

/*
 * Returns the number of pairs i < j with nums[i] + rev(nums[j]) == nums[j] + rev(nums[i]), modulo 1,000,000,007; rev
 * reverses the digits.
 */
int count_nice_pairs(const int *nums, int n);

#endif
