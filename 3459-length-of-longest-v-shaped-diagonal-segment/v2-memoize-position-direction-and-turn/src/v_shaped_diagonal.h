#ifndef V_SHAPED_DIAGONAL_H
#define V_SHAPED_DIAGONAL_H

/*
 * A segment runs diagonally over cells with 1, 2, 0, 2, 0, ... and may turn once by 90 degrees clockwise. Returns the
 * length of the longest one, or 0.
 */
int len_of_v_diagonal(int m, int n, int grid[m][n]);

#endif
