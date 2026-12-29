#ifndef GOOD_TRIPLETS_H
#define GOOD_TRIPLETS_H

/*
 * Returns the number of triples i < j < k in which the numbers i and j differ by at most a, j and k by at most b, and i and k
 * by at most c. All numbers are from 0 to 1000.
 */
int count_good_triplets(const int *arr, int n, int a, int b, int c);

#endif
