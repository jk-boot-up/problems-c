#ifndef COUNT_UNGUARDED_H
#define COUNT_UNGUARDED_H

/*
 * A guard sees all cells up, down, left and right until the next wall or guard. Returns how many cells of the m x n grid
 * are empty and seen by nobody.
 */
int count_unguarded(int m, int n, int (*guards)[2], int guard_count, int (*walls)[2], int wall_count);

#endif
