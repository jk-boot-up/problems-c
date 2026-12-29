#ifndef GRID_QUERIES_H
#define GRID_QUERIES_H

/*
 * For each of the k queries q: start in the upper left cell and move to neighbours (four directions) as long as the numbers
 * are smaller than q. Writes the number of different cells that can be reached to out.
 */
void max_points(int m, int n, int grid[m][n], const int *queries, int k, int *out);

#endif
