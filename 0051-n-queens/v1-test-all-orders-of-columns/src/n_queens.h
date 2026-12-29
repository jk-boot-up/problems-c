#ifndef N_QUEENS_H
#define N_QUEENS_H

#include "vec.h"

/*
 * Returns every way to put n queens on an n x n board without attacks. A board is one string: n rows of '.' and 'Q',
 * separated by '\n'. The caller frees the boards.
 */
StrVec solve_n_queens(int n);

#endif
