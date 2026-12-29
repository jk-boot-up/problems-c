#ifndef REPLACE_NON_COPRIMES_H
#define REPLACE_NON_COPRIMES_H

#include "vec.h"

/*
 * As long as two neighbours have a common divisor above 1, they are replaced by their least common multiple. Returns the
 * final numbers, which do not depend on the order. The caller frees them.
 */
Vec replace_non_coprimes(const int *nums, int n);

#endif
