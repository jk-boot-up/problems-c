#ifndef RESTORE_ARRAY_FROM_PAIRS_H
#define RESTORE_ARRAY_FROM_PAIRS_H

/*
 * The pairs, in any order, are all neighbours in an array of count + 1 different numbers. Writes this array, in one of its
 * two directions, to out.
 */
void restore_array(int (*pairs)[2], int count, int *out);

#endif
