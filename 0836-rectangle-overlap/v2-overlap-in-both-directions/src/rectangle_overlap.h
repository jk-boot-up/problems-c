#ifndef RECTANGLE_OVERLAP_H
#define RECTANGLE_OVERLAP_H

#include <stdbool.h>

/* A rectangle is {left, bottom, right, top}. Returns whether both have a common area larger than 0. */
bool is_rectangle_overlap(const int rec1[4], const int rec2[4]);

#endif
