#ifndef NEAREST_EXIT_H
#define NEAREST_EXIT_H

/*
 * The rows are strings of '.' (free) and '+' (wall). Returns the fewest steps from the entrance {row, column} to another
 * free cell on the border, or -1.
 */
int nearest_exit(int m, int n, char maze[m][n + 1], const int entrance[2]);

#endif
