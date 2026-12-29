#ifndef SPIRAL_WALK_H
#define SPIRAL_WALK_H

/*
 * A walk starts at the given cell to the east and goes around in a growing clockwise spiral, also outside the grid. Writes
 * the {row, column} of all rows * cols cells to out in the order in which they are visited.
 */
void spiral_matrix_iii(int rows, int cols, int r_start, int c_start, int (*out)[2]);

#endif
