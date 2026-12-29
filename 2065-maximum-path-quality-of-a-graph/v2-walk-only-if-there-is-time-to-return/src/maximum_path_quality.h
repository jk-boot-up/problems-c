#ifndef MAXIMUM_PATH_QUALITY_H
#define MAXIMUM_PATH_QUALITY_H

/*
 * Each of the m edges {a, b, time} links two of the n nodes; a node has at most four. A walk starts and ends at node 0 and
 * takes at most max_time. Returns the largest sum of the values of all visited nodes, each counted once.
 */
int maximal_path_quality(const int *values, int n, int (*edges)[3], int m, int max_time);

#endif
