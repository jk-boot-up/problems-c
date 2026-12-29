#ifndef MERGE_STONES_H
#define MERGE_STONES_H

/*
 * A move merges exactly k neighbouring piles into one and costs the number of their stones. Returns the lowest total cost to
 * get a single pile, or -1.
 */
int merge_stones(const int *stones, int n, int k);

#endif
