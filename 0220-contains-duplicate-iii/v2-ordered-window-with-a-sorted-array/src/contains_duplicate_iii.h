#ifndef CONTAINS_DUPLICATE_III_H
#define CONTAINS_DUPLICATE_III_H

#include <stdbool.h>

/* Returns whether two numbers differ by at most value_diff while their indices differ by 1 to index_diff. */
bool contains_nearby_almost_duplicate(const int *nums, int n, int index_diff, int value_diff);

#endif
