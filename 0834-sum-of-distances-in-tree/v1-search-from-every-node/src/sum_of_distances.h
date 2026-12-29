#ifndef SUM_OF_DISTANCES_H
#define SUM_OF_DISTANCES_H

/* A tree has the nodes 0 to n - 1 and n - 1 edges. Writes for each node the sum of its distances to all others to out. */
void sum_of_distances_in_tree(int n, int (*edges)[2], int *out);

#endif
