#ifndef MIN_EDGE_REVERSALS_H
#define MIN_EDGE_REVERSALS_H

/*
 * Without their directions, the n - 1 edges {from, to} form a tree with the nodes 0 to n - 1. Writes to answer[i] how many
 * edges must be reversed so that all nodes can be reached from i.
 */
void min_edge_reversals(int n, int (*edges)[2], int *answer);

#endif
