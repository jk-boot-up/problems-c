#ifndef MAXIMUM_GROUPS_H
#define MAXIMUM_GROUPS_H

/*
 * Puts the nodes 1 to n of a graph with m edges into groups with the numbers 1, 2, ... so that each edge links neighbouring
 * groups. Returns the largest possible number of groups, or -1 if this cannot be done.
 */
int magnificent_sets(int n, int (*edges)[2], int m);

#endif
