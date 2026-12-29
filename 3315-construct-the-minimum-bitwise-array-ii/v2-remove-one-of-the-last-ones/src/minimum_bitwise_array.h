#ifndef MINIMUM_BITWISE_ARRAY_H
#define MINIMUM_BITWISE_ARRAY_H

/* Writes for each prime number the smallest a with (a | a + 1) == nums[i] to out, or -1 if there is none. */
void min_bitwise_array(const int *nums, int n, int *out);

#endif
