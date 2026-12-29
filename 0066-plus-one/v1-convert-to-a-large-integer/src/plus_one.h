#ifndef PLUS_ONE_H
#define PLUS_ONE_H

#include "vec.h"

/* digits is a number, one digit per value. Returns the digits of the number plus 1. The caller frees them. */
Vec plus_one(const int *digits, int n);

#endif
