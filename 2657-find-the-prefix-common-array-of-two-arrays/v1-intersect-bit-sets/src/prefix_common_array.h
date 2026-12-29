#ifndef PREFIX_COMMON_ARRAY_H
#define PREFIX_COMMON_ARRAY_H

/*
 * A and B hold the numbers from 1 to n (n <= 50) in some order. Writes to out[i] how many numbers occur in both among the
 * first i + 1 ones.
 */
void find_the_prefix_common_array(const int *A, const int *B, int n, int *out);

#endif
