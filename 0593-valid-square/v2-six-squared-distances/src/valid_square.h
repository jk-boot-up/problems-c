#ifndef VALID_SQUARE_H
#define VALID_SQUARE_H

#include <stdbool.h>

/* Returns whether the four points {x, y}, given in any order, are the corners of a square with a positive side. */
bool valid_square(const int p1[2], const int p2[2], const int p3[2], const int p4[2]);

#endif
