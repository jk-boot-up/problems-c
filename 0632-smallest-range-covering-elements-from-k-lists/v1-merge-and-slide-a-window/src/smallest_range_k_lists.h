#ifndef SMALLEST_RANGE_K_LISTS_H
#define SMALLEST_RANGE_K_LISTS_H

#include "vec.h"

/* Writes to range the shortest range {from, to} that contains a number of each of the k sorted lists; the first one if several. */
void smallest_range(const Vec *lists, int k, int range[2]);

#endif
