#ifndef FOUR_INTERVALS_H
#define FOUR_INTERVALS_H

#include "vec.h"

/*
 * Chooses at most 4 of the n intervals {left, right, weight}, without a common point, with the largest total weight. Returns
 * their sorted indices; of several choices the lexicographically smallest one. The caller frees the result.
 */
Vec maximum_weight(int (*intervals)[3], int n);

#endif
