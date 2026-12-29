#ifndef SLIDING_WINDOW_MAXIMUM_H
#define SLIDING_WINDOW_MAXIMUM_H

#include "vec.h"

/* Returns the maximum of every k neighbouring values (1 <= k <= n). The caller frees them. */
Vec max_sliding_window(const int *nums, int n, int k);

#endif
