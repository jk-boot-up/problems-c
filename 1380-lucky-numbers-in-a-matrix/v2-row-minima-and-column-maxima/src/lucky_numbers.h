#ifndef LUCKY_NUMBERS_H
#define LUCKY_NUMBERS_H

#include "vec.h"

/*
 * All numbers are different. Returns those that are the smallest of their row and the largest of their column. The caller
 * frees them.
 */
Vec lucky_numbers(int m, int n, int matrix[m][n]);

#endif
