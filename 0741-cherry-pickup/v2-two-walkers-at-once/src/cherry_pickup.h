#ifndef CHERRY_PICKUP_H
#define CHERRY_PICKUP_H

/*
 * Cells are 0 (empty), 1 (a cherry) or -1 (blocked). Walk from the upper left to the lower right cell, only right and down,
 * and back, only left and up. Returns the most cherries that can be picked, or 0 if there is no way.
 */
int cherry_pickup(int n, int grid[n][n]);

#endif
