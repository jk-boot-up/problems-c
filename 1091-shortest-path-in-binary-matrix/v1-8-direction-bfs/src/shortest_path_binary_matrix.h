#ifndef SHORTEST_PATH_BINARY_MATRIX_H
#define SHORTEST_PATH_BINARY_MATRIX_H

/*
 * Returns the number of cells on the shortest way over cells with 0 from the top left to the bottom right corner, or -1.
 * Steps go to all 8 neighbours.
 */
int shortest_path_binary_matrix(int n, int grid[n][n]);

#endif
