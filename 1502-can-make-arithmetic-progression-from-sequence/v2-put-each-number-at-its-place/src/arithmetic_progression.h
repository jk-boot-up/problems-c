#ifndef ARITHMETIC_PROGRESSION_H
#define ARITHMETIC_PROGRESSION_H

#include <stdbool.h>

/* Returns whether the n >= 2 numbers can be put in an order in which all neighbours have the same difference. */
bool can_make_arithmetic_progression(const int *arr, int n);

#endif
