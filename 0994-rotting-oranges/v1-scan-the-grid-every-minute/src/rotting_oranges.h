#ifndef ROTTING_ORANGES_H
#define ROTTING_ORANGES_H

/*
 * 0 is an empty cell, 1 a fresh orange and 2 a rotten one, which spoils its neighbours in a minute. Returns the minutes
 * until no orange is fresh, or -1 if that never happens. The grid is changed.
 */
int oranges_rotting(int m, int n, int grid[m][n]);

#endif
