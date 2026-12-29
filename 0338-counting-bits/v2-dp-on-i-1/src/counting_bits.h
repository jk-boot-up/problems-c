#ifndef COUNTING_BITS_H
#define COUNTING_BITS_H

#include "vec.h"

/* Returns how many bits are 1 in each of the numbers 0 to n. The caller frees them. */
Vec count_bits(int n);

#endif
