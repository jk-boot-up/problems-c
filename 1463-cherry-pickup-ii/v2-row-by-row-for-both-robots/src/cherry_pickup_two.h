#ifndef CHERRY_PICKUP_TWO_H
#define CHERRY_PICKUP_TWO_H

/*
 * Two robots start in the upper corners and move down one row per step, straight or diagonally. Each cell gives its cherries
 * once. Returns the largest number they can collect together.
 */
int cherry_pickup(int m, int n, int grid[m][n]);

#endif
