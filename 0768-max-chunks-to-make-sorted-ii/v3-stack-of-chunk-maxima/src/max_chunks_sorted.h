#ifndef MAX_CHUNKS_SORTED_H
#define MAX_CHUNKS_SORTED_H

/*
 * Returns the largest number of contiguous chunks into which the array can be cut so that sorting each chunk sorts the whole
 * array.
 */
int max_chunks_to_sorted(const int *arr, int n);

#endif
