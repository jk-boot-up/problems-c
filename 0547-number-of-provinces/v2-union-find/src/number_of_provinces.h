#ifndef NUMBER_OF_PROVINCES_H
#define NUMBER_OF_PROVINCES_H

/* is_connected[i][j] is 1 if the cities i and j have a direct road. Returns the number of groups of joined cities. */
int find_circle_num(int n, int is_connected[n][n]);

#endif
