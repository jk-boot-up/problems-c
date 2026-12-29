#ifndef WAYS_TO_COMPUTE_H
#define WAYS_TO_COMPUTE_H

#include "vec.h"

/*
 * The expression consists of numbers and the operators +, - and *. Returns the results of all ways to set parentheses, in
 * any order. The caller frees them.
 */
Vec diff_ways_to_compute(const char *expression);

#endif
