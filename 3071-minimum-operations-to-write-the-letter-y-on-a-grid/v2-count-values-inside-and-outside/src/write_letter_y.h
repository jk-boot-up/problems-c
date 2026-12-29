#ifndef WRITE_LETTER_Y_H
#define WRITE_LETTER_Y_H

/*
 * The Y on a grid with an odd side n consists of both diagonals down to the center and the line below it. Returns the fewest
 * cells (0, 1 or 2) to change so that the Y has one value and all other cells have another one.
 */
int minimum_operations_to_write_y(int n, int grid[n][n]);

#endif
