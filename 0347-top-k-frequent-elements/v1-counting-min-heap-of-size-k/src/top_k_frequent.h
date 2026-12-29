#ifndef TOP_K_FREQUENT_H
#define TOP_K_FREQUENT_H

#include "vec.h"

/* Returns the k values that occur most often, in any order. The caller frees them. */
Vec top_k_frequent(const int *nums, int n, int k);

#endif
