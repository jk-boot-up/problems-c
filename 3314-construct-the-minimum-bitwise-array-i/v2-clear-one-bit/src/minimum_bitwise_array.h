#ifndef MINIMUM_BITWISE_ARRAY_H
#define MINIMUM_BITWISE_ARRAY_H

/* Writes for each of the n primes the smallest x with (x | (x + 1)) == prime to out, or -1. */
void min_bitwise_array(const int *nums, int n, int *out);

#endif
