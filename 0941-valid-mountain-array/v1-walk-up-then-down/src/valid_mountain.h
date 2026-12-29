#ifndef VALID_MOUNTAIN_H
#define VALID_MOUNTAIN_H

#include <stdbool.h>

/* Returns whether the numbers rise strictly up to a peak, which is not at an end, and then fall strictly. */
bool valid_mountain_array(const int *arr, int n);

#endif
