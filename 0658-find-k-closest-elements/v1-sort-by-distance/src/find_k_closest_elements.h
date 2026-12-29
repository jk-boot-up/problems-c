#ifndef FIND_K_CLOSEST_ELEMENTS_H
#define FIND_K_CLOSEST_ELEMENTS_H

#include "vec.h"

/* arr is sorted. Returns the k numbers closest to x in ascending order; if two are equally close, the smaller one wins. */
Vec find_closest_elements(const int *arr, int n, int k, int x);

#endif
