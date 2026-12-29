#ifndef SPLIT_SAME_AVERAGE_H
#define SPLIT_SAME_AVERAGE_H

#include <stdbool.h>

/*
 * Returns whether the n <= 30 numbers (>= 0) can be divided into two parts, both not empty, with the same average.
 */
bool split_array_same_average(const int *nums, int n);

#endif
