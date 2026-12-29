#ifndef COMBINATIONS_H
#define COMBINATIONS_H

#include "vec.h"

/* Returns every way to choose k of the numbers 1 to n. The caller frees them. */
Vec2 combine(int n, int k);

#endif
