#ifndef VALID_SUDOKU_H
#define VALID_SUDOKU_H

#include <stdbool.h>

/* board holds 9 rows of digits and '.'. Returns whether no digit repeats in a row, a column or a 3x3 box. */
bool is_valid_sudoku(char *const board[9]);

#endif
