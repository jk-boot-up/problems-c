#ifndef MIN_COST_VALID_PATH_H
#define MIN_COST_VALID_PATH_H

/*
 * Each cell holds an arrow: 1 right, 2 left, 3 down, 4 up. Returns the fewest arrows to change until they lead from the top
 * left to the bottom right cell.
 */
int min_cost(int m, int n, int grid[m][n]);

#endif
