#ifndef FLOWERS_IN_FULL_BLOOM_H
#define FLOWERS_IN_FULL_BLOOM_H

/*
 * Each of the n flowers is in bloom on the days {first, last}. Writes to answer[i] how many are in bloom when person i of
 * count arrives, on day people[i].
 */
void full_bloom_flowers(int (*flowers)[2], int n, const int *people, int count, int *answer);

#endif
