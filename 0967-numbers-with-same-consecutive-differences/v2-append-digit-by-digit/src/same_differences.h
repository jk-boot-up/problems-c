#ifndef SAME_DIFFERENCES_H
#define SAME_DIFFERENCES_H

#include "vec.h"

/*
 * Returns all numbers with n >= 2 digits and no leading 0 in which neighbouring digits differ by k. The caller frees the
 * result.
 */
Vec nums_same_consec_diff(int n, int k);

#endif
