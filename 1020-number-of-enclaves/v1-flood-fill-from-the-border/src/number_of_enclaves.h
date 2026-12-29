#ifndef NUMBER_OF_ENCLAVES_H
#define NUMBER_OF_ENCLAVES_H

/* Returns the number of land cells (1) from which no way over land leads to the border of the grid. */
int num_enclaves(int m, int n, int grid[m][n]);

#endif
