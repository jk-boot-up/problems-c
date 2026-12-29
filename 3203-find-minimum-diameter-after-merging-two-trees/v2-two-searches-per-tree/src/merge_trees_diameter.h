#ifndef MERGE_TREES_DIAMETER_H
#define MERGE_TREES_DIAMETER_H

/*
 * Two trees with m and n edges have the nodes 0 to m and 0 to n. Joins them by one edge and returns the smallest possible
 * length of the longest path in the new tree.
 */
int minimum_diameter_after_merge(int (*edges1)[2], int m, int (*edges2)[2], int n);

#endif
