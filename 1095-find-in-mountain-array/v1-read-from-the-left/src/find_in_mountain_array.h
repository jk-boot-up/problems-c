#ifndef FIND_IN_MOUNTAIN_ARRAY_H
#define FIND_IN_MOUNTAIN_ARRAY_H

/* Returns the number at an index of the hidden mountain array. */
typedef int (*Get)(int index);

/*
 * The numbers in a mountain array of this length rise strictly up to a peak and then fall strictly. Returns the smallest
 * index of the target, or -1, with few calls of get.
 */
int find_in_mountain_array(int target, Get get, int length);

#endif
