#ifndef MONOTONIC_ARRAY_H
#define MONOTONIC_ARRAY_H

#include <stdbool.h>

/* Returns whether the n >= 1 numbers never fall or never rise. */
bool is_monotonic(const int *nums, int n);

#endif
